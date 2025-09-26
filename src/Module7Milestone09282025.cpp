// initialising
#include <iostream>
#include <thread>
using namespace std;


// function for counter 1
void counterOne() {
	for (int i = 0; i < 21; i++) {
		cout << "Counter One: " << i <<endl;
	}
}


// function for counter 2
void counterTwo() {
	for (int i = 0; i < 21; i++) {
		cout << "Counter Two: " << i << endl;

	}
}

int main () {
	// thread that calls counterOne
	std::thread first (counterOne);
	first.join();
	cout << "Thread finished." << endl;

	// thread that calls counterTwo
	std::thread second (counterTwo);
	second.join();
	cout << "Thread finished." << endl;





