#pragma once

#include "Queue.h"
#include "Job.h"
#include <vector>
#include <thread>

namespace pr {

void poolworker(Queue<Job>&queue){//pool pour pas que ça se confonde
	while(true){
		Job * j = queue.pop();
		if(!j) break;
		j->run();
		delete j;
	}
}
class Pool {
	public :
		bool started;
		Queue<Job> queue;
		std::vector<std::thread> workers;
		Pool(int taille_queue) : queue(taille_queue), started(false){}
		void start(int nbthread) {
			started = true;
			for(int i = 0; i < nbthread ; ++i){
				workers.push_back(std::thread (poolworker, std::ref(queue)));
			}
		}
		//ajoute tache dans la queue
		void submit(Job* job){
			queue.push(job);
		}
		void stop(){
			for(auto &t : workers){
				submit(nullptr);
			}
			for(auto &t : workers){
				t.join();
			}
			workers.clear();
			started = false;
		}
	~Pool(){
		if(started){stop();}
	}
};
}
/*
namespace pr {
class Pool {
	Queue<Job> queue;
	std::vector<std::thread> threads;
public:
	// create a pool with a queue of given size
	Pool(int qsize) {//TODO
	}
	// start the pool with nbthread workers
	void start (int nbthread) {
		//TODO
		for (int i = 0; i < nbthread; i++) {
			// syntaxe pour passer une methode membre au thread
			threads.emplace_back(&Pool::worker, this);
		}
	}

	// submit a job to be executed by the pool
	bool submit (Job * job) {//TODO return false; }
	
	// initiate shutdown, wait for threads to finish
	void stop() { }
	

private:
	// worker thread function
	void worker() { //todo
	}
};

}
*/