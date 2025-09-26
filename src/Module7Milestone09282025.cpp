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

		if (i == 20 ) { // to make sure counter 2 stars when it hits 20

			{
				lock_guard<mutex> lock(mut); // locking before switching
				good = true;
			}
			cv.notify_one(); // telling counter 2 its done
		}
	}
	cout << "Thread One finished." << endl;
}

// function for counter 2
void counterTwo() {
	unique_lock<mutex> lock(mut); // locking so it doenst start
	cv.wait(lock, [] { return good; });

	for (int i = 20; i > -1; i--) {
		cout << "Counter Two: " << i << endl;

	}
	cout << "Thread Two finished." << endl;
}


int main () {

	try {
		// thread that calls counterOne
		thread first (counterOne);
		// thread that calls counterTwo
		thread second (counterTwo);

		first.join();
		second.join();

		if (!good) {

			throw 67;
		}
	}
	catch (int errorCode) {
		cout <<"something went wrong: " << errorCode << endl;

	}

	cout << "All counting complete" << endl;
}

// Alex T 09262025

