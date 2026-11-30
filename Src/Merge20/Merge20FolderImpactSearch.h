// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20FolderImpactSearch.h
 *
 * @brief Background folder-impact aggregation (Merge20
 * best-workflow B6).
 *
 * The B5 engine (CMerge20ImpactSearch) searches one file's
 * symbols at a time. This class chains those searches, one file
 * after another, on a single background thread: for every
 * classified file with S4 symbols it runs the B5 search over the
 * whole compared folder, rolls the finished result up with
 * Merge20FolderImpactSummarizeResult, and reports it to the
 * sink. The UI thread never blocks: the folder list stays
 * scrollable and selectable while the run goes on (acceptance
 * (c)), and the 100-1000-file timing is reported once at the end
 * (acceptance (d)).
 *
 * Thread contract (D7/B5 shape): Start / QueueJobs / Stop run on
 * the UI thread only; the sink callbacks run on the aggregator
 * worker thread and must not touch a window from them (the
 * folder view forwards them with PostMessage, as the B5 dock
 * does). The sink must outlive the search, or Stop() must be
 * called first; the destructor stops and joins the worker.
 *
 * Two threads are involved, on purpose: the aggregator thread
 * owns the job queue and waits for each file's search to finish,
 * while the inner B5 search runs on its own single worker (the
 * D7 one-worker rule, so hits arrive in folder-list order and
 * the 80-hit cutoff is exact). CMerge20ImpactSearch::Start
 * joins the previous inner worker, so the aggregator calls it
 * from its own thread, never from the inner worker thread
 * (joining itself would deadlock) and never from the UI thread
 * while a run is going. Stop() from the UI thread only signals
 * and joins: it never runs a search itself.
 *
 * Jobs already queued (or running) in the current run are never
 * queued twice: re-classification resets a file to not-computed
 * and re-queues it, but a file queued while its earlier search
 * is still running is skipped, so a bulk classification drain
 * (which queues one job per classified file) cannot flood the
 * queue with duplicates.
 *
 * FORM comparison never starts an aggregation (FORM is
 * visualisation-only). 3-way folder compares never queue a job:
 * their files have no S4 symbols, so Merge20FolderImpact-
 * NeedsComputation is false for every one of them.
 */
#pragma once

#include <atomic>
#include <condition_variable>
#include <deque>
#include <memory>
#include <mutex>
#include <set>
#include <vector>
#include "Merge20/Merge20FolderImpact.h"
#include "Merge20/Merge20Grep.h"
#include "Merge20/Merge20ImpactSearch.h"

class Merge20FolderImpactWorker;
namespace Poco { class ThreadPool; }

/** @brief Worker-to-view progress message (Grep uses WM_USER + 100, bulk classify + 101). */
#define WM_MERGE20_FOLDER_IMPACT (WM_USER + 102)

/** @brief One file to aggregate: relative path plus the S4 symbols to search for. */
struct Merge20FolderImpactJob
{
	String relPath;
	std::vector<String> symbols;
};

/** @brief One pending item the view drains on WM_MERGE20_FOLDER_IMPACT. */
struct Merge20FolderImpactPendingItem
{
	enum class Kind
	{
		Started,  /**< The search for relPath started (the column shows an ellipsis). */
		Done,     /**< The search for relPath finished (summary holds the roll-up). */
		Finished  /**< The whole run finished (filesDone / totalHits / elapsedMs hold the log line). */
	};
	Kind kind = Kind::Started;
	String relPath; /**< Started / Done: file the item is about. */
	Merge20FolderImpactSummary summary; /**< Done: roll-up of the finished search. */
	int filesDone = 0; /**< Finished: files actually searched in this run. */
	int totalHits = 0; /**< Finished: summed hit counts of this run. */
	long long elapsedMs = 0; /**< Finished: wall time of this run. */
};

/**
 * @brief Sink for folder-impact results (implemented by the folder view).
 * All methods run on the aggregator worker thread: forward to the
 * UI thread before touching any window.
 */
struct IMerge20FolderImpactSink
{
	virtual ~IMerge20FolderImpactSink() = default;
	/** @brief The search for one file started (worker thread). */
	virtual void OnMerge20FolderImpactFileStarted(const String& relPath) = 0;
	/** @brief The search for one file finished (worker thread). */
	virtual void OnMerge20FolderImpactFileDone(const String& relPath, const Merge20FolderImpactSummary& summary) = 0;
	/** @brief The whole run finished (worker thread). Always called exactly once per Start, unless the run was stopped. */
	virtual void OnMerge20FolderImpactFinished(int filesDone, int totalHits, long long elapsedMs) = 0;
};

class CMerge20FolderImpactSearch : public IMerge20ImpactSearchSink
{
public:
	CMerge20FolderImpactSearch();
	~CMerge20FolderImpactSearch();

	/**
	 * @brief Start a background run over the given jobs (UI thread only).
	 * A running run is stopped (joined) first, so the new run
	 * starts clean. Jobs with no symbols are skipped (they have
	 * nothing to search for); an empty job list after that starts
	 * no worker and reports nothing. The file list is the folder
	 * file list (CDirView::Merge20BuildGrepFiles), snapshotted
	 * here; later classifications queue into the running run
	 * through QueueJobs instead of restarting it.
	 * @param [in] files Folder file list (both panes of every file).
	 * @param [in] jobs Files to aggregate, in folder-list order.
	 * @param [in] guessEncodingType OPT_CP_DETECT value, read on the UI thread.
	 * @param [in] pSink Result sink (must outlive the search; may be null, in which case results are counted but not delivered).
	 */
	void Start(std::vector<Merge20GrepFile> files, std::vector<Merge20FolderImpactJob> jobs,
		int guessEncodingType, IMerge20FolderImpactSink* pSink);
	/**
	 * @brief Append jobs to a running run (UI thread only).
	 * @param [in] jobs Files to aggregate next.
	 * @return False when no run is active (the caller starts one
	 *         instead with Start); true otherwise. Jobs already
	 *         queued or running in this run are skipped.
	 */
	bool QueueJobs(std::vector<Merge20FolderImpactJob> jobs);
	/** @brief Stop a running run and wait for the worker to end (idempotent). */
	void Stop();
	/** @brief True while a run is running. */
	bool IsRunning() const { return m_bRunning.load(); }

	// IMerge20ImpactSearchSink (inner B5 worker thread, or the
	// aggregator thread itself when the inner search reports an
	// empty-symbol result synchronously from Start).
	/** @brief One hit found: unused (the roll-up reads the finished result, not the stream). */
	void OnMerge20ImpactHit(const Merge20ImpactHit& hit) override;
	/** @brief One file's search finished: roll it up, report it, wake the aggregator. */
	void OnMerge20ImpactFinished(const Merge20ImpactResult& result) override;

	// Aggregator-worker-thread interface (called from Merge20FolderImpactWorker only).
	/** @brief The job loop: one B5 search per queued job, in order, until the queue empties or a stop is requested. */
	void RunAggregation();
	/** @brief Stop requested. */
	bool ShouldStop() const { return m_bStop.load(); }

private:
	/** @brief Take the next queued job, or false when the queue is empty. */
	bool TakeNextJob(Merge20FolderImpactJob& job);
	/** @brief Queue jobs without the running check (caller holds the queue mutex and the run is active). */
	void AppendJobsLocked(std::vector<Merge20FolderImpactJob> jobs);
	/** @brief Lower-case one relative path for the dedupe set (Windows paths). */
	static String LowerRelPath(const String& relPath);

	std::vector<Merge20GrepFile> m_files; /**< Folder file list, snapshotted at Start. */
	std::deque<Merge20FolderImpactJob> m_jobs; /**< Jobs waiting for their search (queue mutex). */
	std::set<String> m_seenRelPaths; /**< Lower-cased relPaths queued or running in this run (queue mutex). */
	std::mutex m_queueMutex; /**< Guards m_jobs, m_seenRelPaths and the m_bRunning flip at run end. */
	int m_nGuessEncodingType; /**< OPT_CP_DETECT value read on the UI thread. */
	IMerge20FolderImpactSink* m_pSink; /**< Result sink, or nullptr. */
	CMerge20ImpactSearch m_search; /**< The B5 search, reused one file at a time. */
	std::mutex m_searchMutex; /**< Serialises inner Start/Stop (aggregator thread vs UI-thread Stop). */
	std::mutex m_resultMutex; /**< Guards m_bCurrentDone. */
	std::condition_variable m_cvDone; /**< Signalled when one file's search finished (or a stop was requested). */
	bool m_bCurrentDone = false; /**< True when the current file's search reported its result. */
	Merge20FolderImpactSummary m_lastSummary; /**< Roll-up of the current file's finished search (result mutex). */
	String m_currentRelPath; /**< File the current search is about (for the Done report). */
	std::atomic<bool> m_bStop; /**< Stop requested (Stop, or destruction). */
	std::atomic<bool> m_bRunning; /**< True while the aggregator runs. */
	std::unique_ptr<Poco::ThreadPool> m_pPool; /**< Single-worker pool (D7 precedent). */
	std::shared_ptr<Merge20FolderImpactWorker> m_pWorker; /**< Running aggregator worker, or nullptr. */
};
