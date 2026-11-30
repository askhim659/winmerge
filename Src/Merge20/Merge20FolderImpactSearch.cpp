// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20FolderImpactSearch.cpp
 *
 * @brief Implementation of the background folder-impact
 * aggregation (Merge20 best-workflow B6).
 *
 * The chaining is the only new logic here: one B5 search per
 * queued file, in folder-list order, on a single aggregator
 * thread. The matching, the file reading, the encoding detection
 * and the 80-hit cutoff are all the inner search's (B5), and the
 * counting is the pure module's (Merge20FolderImpact-
 * SummarizeResult). The aggregator waits for each file's
 * OnMerge20ImpactFinished before starting the next file, so the
 * per-file results arrive in queue order and the 80-hit cutoff
 * stays exact per file.
 *
 * Cost note: one file's search scans the whole compared folder,
 * so a run over N classified files reads O(N) files N times.
 * The 80-hit cutoff stops a scan early once a symbol is common
 * enough, but rarely-used symbols scan everything. That is why
 * the run is background (the UI thread never waits) and why the
 * finished report carries the wall time: the D10-style log line
 * (`Merge20 folder impact: N files, M hits, T ms`) is the B6
 * acceptance (d) record for 100-1000-file folders. There is no
 * in-run stop button in this slice (no command ID was available
 * for one); closing the folder compare stops the run.
 *
 * This file stays ASCII: no Japanese literal is needed here (the
 * log line is English, like the D10 bulk-classify line).
 */
#include "StdAfx.h"
#include "Merge20/Merge20FolderImpactSearch.h"
#include <Poco/ThreadPool.h>
#include <Poco/Runnable.h>
#include <chrono>
#include <cwctype>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

/**
 * @brief Aggregator worker (file-local, D7/B5 precedent).
 * A trivial trampoline: the search object owns the queue and
 * the inner search, and this worker only runs its job loop.
 * Never touches a CWnd or a CMergeDoc.
 */
class Merge20FolderImpactWorker : public Poco::Runnable
{
public:
	explicit Merge20FolderImpactWorker(CMerge20FolderImpactSearch* pSearch)
		: m_pSearch(pSearch)
	{
	}
	void run() override { m_pSearch->RunAggregation(); }

private:
	CMerge20FolderImpactSearch* m_pSearch;
};

CMerge20FolderImpactSearch::CMerge20FolderImpactSearch()
	: m_nGuessEncodingType(0)
	, m_pSink(nullptr)
	, m_bCurrentDone(false)
	, m_bStop(false)
	, m_bRunning(false)
{
}

CMerge20FolderImpactSearch::~CMerge20FolderImpactSearch()
{
	// Belt and braces: Stop() already joined the worker, but the
	// search object may outlive its owner (member of the view).
	Stop();
}

void CMerge20FolderImpactSearch::Start(std::vector<Merge20GrepFile> files, std::vector<Merge20FolderImpactJob> jobs,
	int guessEncodingType, IMerge20FolderImpactSink* pSink)
{
	// A previous run (finished or stopped) is joined here so the
	// new run starts clean.
	Stop();
	m_bStop = false;
	m_files = std::move(files);
	m_nGuessEncodingType = guessEncodingType;
	m_pSink = pSink;
	{
		std::lock_guard<std::mutex> lock(m_queueMutex);
		m_jobs.clear();
		m_seenRelPaths.clear();
		AppendJobsLocked(std::move(jobs));
		if (m_jobs.empty())
		{
			// Nothing to search for (no symbols anywhere): no
			// worker, no report. The caller queued nothing
			// searchable.
			return;
		}
		m_bRunning = true;
	}
	m_pWorker = std::make_shared<Merge20FolderImpactWorker>(this);
	m_pPool = std::make_unique<Poco::ThreadPool>(1, 1);
	m_bRunning = true;
	m_pPool->start(*m_pWorker);
}

bool CMerge20FolderImpactSearch::QueueJobs(std::vector<Merge20FolderImpactJob> jobs)
{
	std::lock_guard<std::mutex> lock(m_queueMutex);
	if (!m_bRunning.load())
		return false;
	AppendJobsLocked(std::move(jobs));
	return true;
}

void CMerge20FolderImpactSearch::Stop()
{
	// UI thread only: joinAll from the worker itself would deadlock.
	m_bStop = true;
	m_cvDone.notify_all();
	{
		// The inner search joins its own worker; the aggregator
		// only ever calls Start under this mutex, so the join
		// cannot race a new inner run.
		std::lock_guard<std::mutex> lock(m_searchMutex);
		m_search.Stop();
	}
	if (m_pPool != nullptr)
	{
		m_pPool->joinAll();
		m_pPool.reset();
	}
	m_pWorker.reset();
	m_bRunning = false;
}

void CMerge20FolderImpactSearch::OnMerge20ImpactHit(const Merge20ImpactHit& /*hit*/)
{
	// Unused: the roll-up reads the finished result, not the
	// per-hit stream, so the aggregator does not need the hits
	// one by one.
}

void CMerge20FolderImpactSearch::OnMerge20ImpactFinished(const Merge20ImpactResult& result)
{
	// Runs on the inner search's worker thread (or synchronously
	// on the aggregator thread when the inner search reported an
	// empty-symbol result from Start). Either way it only touches
	// the result mutex, the condition variable and the outer sink:
	// never the search mutex, so it cannot deadlock with Stop().
	const Merge20FolderImpactSummary summary = Merge20FolderImpactSummarizeResult(result);
	if (m_pSink != nullptr)
		m_pSink->OnMerge20FolderImpactFileDone(m_currentRelPath, summary);
	{
		std::lock_guard<std::mutex> lock(m_resultMutex);
		m_lastSummary = summary;
		m_bCurrentDone = true;
	}
	m_cvDone.notify_all();
}

void CMerge20FolderImpactSearch::RunAggregation()
{
	const std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
	int filesDone = 0;
	int totalHits = 0;
	for (;;)
	{
		if (ShouldStop())
			break;
		Merge20FolderImpactJob job;
		if (!TakeNextJob(job))
			break;
		if (job.symbols.empty())
			continue;
		{
			std::lock_guard<std::mutex> lock(m_resultMutex);
			m_bCurrentDone = false;
		}
		m_currentRelPath = job.relPath;
		if (m_pSink != nullptr)
			m_pSink->OnMerge20FolderImpactFileStarted(job.relPath);
		{
			// The inner Start joins the previous inner worker:
			// called from this aggregator thread, never from the
			// inner worker thread itself.
			std::lock_guard<std::mutex> lock(m_searchMutex);
			m_search.Start(m_files, job.symbols, job.relPath, m_nGuessEncodingType, this);
		}
		{
			std::unique_lock<std::mutex> lock(m_resultMutex);
			m_cvDone.wait(lock, [&] { return m_bCurrentDone || m_bStop.load(); });
			if (m_bStop.load())
				break;
			totalHits += m_lastSummary.hitCount;
		}
		++filesDone;
	}
	const bool stopped = ShouldStop();
	{
		// The running flip at run end shares the queue mutex
		// with QueueJobs, so a job cannot be appended to a dead
		// queue after this point (QueueJobs sees not-running).
		std::lock_guard<std::mutex> lock(m_queueMutex);
		m_bRunning = false;
	}
	if (!stopped && m_pSink != nullptr)
	{
		const long long ms = std::chrono::duration_cast<std::chrono::milliseconds>(
			std::chrono::steady_clock::now() - start).count();
		m_pSink->OnMerge20FolderImpactFinished(filesDone, totalHits, ms);
	}
}

bool CMerge20FolderImpactSearch::TakeNextJob(Merge20FolderImpactJob& job)
{
	std::lock_guard<std::mutex> lock(m_queueMutex);
	if (m_jobs.empty())
		return false;
	job = std::move(m_jobs.front());
	m_jobs.pop_front();
	return true;
}

void CMerge20FolderImpactSearch::AppendJobsLocked(std::vector<Merge20FolderImpactJob> jobs)
{
	// Caller holds m_queueMutex and the run is active. Jobs with
	// no symbols have nothing to search for; jobs already queued
	// or running in this run are skipped (the bulk drain queues
	// one job per classified file, and a file re-classified
	// mid-run re-queues itself through the same path).
	for (Merge20FolderImpactJob& job : jobs)
	{
		if (job.symbols.empty())
			continue;
		const String key = LowerRelPath(job.relPath);
		if (m_seenRelPaths.count(key) != 0)
			continue;
		m_seenRelPaths.insert(key);
		m_jobs.push_back(std::move(job));
	}
}

String CMerge20FolderImpactSearch::LowerRelPath(const String& relPath)
{
	String lowered = relPath;
	for (size_t i = 0; i < lowered.size(); ++i)
		lowered[i] = std::towlower(lowered[i]);
	return lowered;
}
