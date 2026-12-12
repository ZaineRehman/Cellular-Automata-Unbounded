#pragma once

#include <vector>
#include <thread>
#include <atomic>
#include <condition_variable>


/*
// calculate next generation then render
std::vector<std::thread> threads {};

// chunks are horizontal slices
int yChunkSize = SimState::cellsHeight / SimState::numThreads;
int overflow = SimState::cellsHeight % SimState::numThreads;

for (size_t t = 0; t < SimState::numThreads; ++t) {
	threads.push_back(std::thread(doCellCalc, 
		yChunkSize*t, yChunkSize*(t+1) + (t == SimState::numThreads-1 ? overflow : 0), 
		0, SimState::cellsWidth
	));
}

for (std::thread& t : threads) t.join();

SimState::cellMap.swap(SimState::newMap);

if (SimState::paused > 0) SimState::paused--;
*/


class ThreadPool {
public:
	struct TaskInfo {
		size_t yStart;
		size_t yEnd;
		size_t xStart;
		size_t xEnd;
	};

	std::vector<std::thread> threads;
	// max threads is 32
	TaskInfo taskInfo[32];
	// signifies that its go time
	std::atomic<bool> readyFreddy[32];
	// signifies thread termination
	std::atomic<bool> threadsGoing[32];
	// current number of working threads
	size_t workingThreads;

	std::mutex mtx;
	std::condition_variable cv;


	ThreadPool(size_t numThreads) {
		workingThreads = numThreads;

		for (size_t i = 0; i < 32; ++i) { readyFreddy[i] = false; }
		
		for (size_t i = 0; i < workingThreads; ++i) {
			threadsGoing[i] = true;
			threads.push_back(std::thread(&ThreadPool::idleWork, this, i));
		}
	}
	
	~ThreadPool() {
		// little 3 step process we got going on here

		for (size_t i = 0; i < workingThreads; ++i) threadsGoing[i] = false;

		cv.notify_all();

		for (auto& t : threads) t.join();
	}


	void idleWork(size_t ti);

	void addTask(size_t index, size_t yStart, size_t yEnd, size_t xStart, size_t xEnd);

	void doTasksAndWait();

	void updateThreadAmount(size_t numThreads);
};