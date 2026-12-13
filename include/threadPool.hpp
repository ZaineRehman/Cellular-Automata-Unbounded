#pragma once

#include <vector>
#include <thread>
#include <atomic>
#include <condition_variable>


// if you call methods in the wrong order you are fucked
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

		for (size_t i = 0; i < workingThreads; ++i) threadsGoing[i] = false;  // 1

		cv.notify_all();  // 2

		for (auto& t : threads) t.join();  // 3
	}


	void idleWork(size_t ti);

	void addTask(size_t index, size_t yStart, size_t yEnd, size_t xStart, size_t xEnd);

	void doTasksAndWait();

	void updateThreadAmount(size_t numThreads);
};