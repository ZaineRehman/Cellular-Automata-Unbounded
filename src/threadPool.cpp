#include "threadPool.hpp"

#include <vector>
#include <thread>
#include <atomic>
#include <condition_variable>

#include "sim.hpp"
#include "util.hpp"



void ThreadPool::idleWork(size_t ti) {
	while (threadsGoing[ti]) {
		std::unique_lock<std::mutex> lock (mtx);

		// wait until readyFreddy[ti] is true
		cv.wait(lock, [&] { return readyFreddy[ti] || !threadsGoing[ti]; });
		// terminate on fonem
		if (!threadsGoing[ti]) return;

		lock.unlock();
		
		TaskInfo task = taskInfo[ti];
		doCellCalc(task.yStart, task.yEnd, task.xStart, task.xEnd);

		// signify task end
		readyFreddy[ti] = false;
	}
}

void ThreadPool::addTask(size_t index, size_t yStart, size_t yEnd, size_t xStart, size_t xEnd) {
	std::lock_guard<std::mutex> lock(mtx);
	taskInfo[index] = TaskInfo{yStart, yEnd, xStart, xEnd};
}

void ThreadPool::doTasksAndWait() {
	for (size_t i = 0; i < workingThreads; ++i) {
		readyFreddy[i] = true;
	}
	// tell 'em
	cv.notify_all();

	// wait until all threads are done
	bool working = true;
	while (working) {
		working = false;
		for (size_t i = 0; i < workingThreads; ++i) {
			if (readyFreddy[i]) {
				working = true;
			}
		}
	}
}

void ThreadPool::updateThreadAmount(size_t numThreads) {
	while (numThreads > workingThreads) {
		threadsGoing[workingThreads] = true;

		threads.push_back(std::thread(&ThreadPool::idleWork, this, workingThreads));
		workingThreads++;
	}
	
	while (numThreads < workingThreads) {
		threadsGoing[workingThreads-1] = false;
		cv.notify_all();

		threads[workingThreads-1].join();
		threads.pop_back();
		workingThreads--;
	}
}