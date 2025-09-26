// initialising
#include <iostream>
#include <thread>
#include <condition_variable>
#include <mutex>
using namespace std;

std:: mutex mut; // cutting access
std:: condition_variable cv; // signal to do whatever
bool good = false; // connection


// function for counter 1
void counterOne() {

	for (int i = 0; i < 21; i++) {
		cout << "Counter One: " << i <<endl;
	{

	}
		lock_guard<mutex> lock(mut); // locking before switching
		good = true;
	}
	cv.notify_one(); // telling counter 2 its done
}


// function for counter 2
void counterTwo() {
	unique_lock<mutex> lock(mut); // locking so it doenst start
	cv.wait(lock, [] { return good; });

	for (int i = 20; i > -1; i--) {
		cout << "Counter Two: " << i << endl;

	}
}


int main () {
	// thread that calls counterOne
	std::thread first (counterOne);
	cout << "Thread One finished." << endl;

	// thread that calls counterTwo
	std::thread second (counterTwo);
	cout << "Thread Two finished." << endl;

	first.join();
	second.join();
}

