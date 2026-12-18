#include<iostream>
#include<string>

using namespace std;

class ExceptieCustom : public exception
{
public:
	ExceptieCustom(const char* mesaj) :exception(mesaj) {}
};

template<typename T, typename Q>
class BugetInterface {
public:
	virtual T adunare(T a, Q b) = 0;
	virtual T scadere(T a, T b) = 0;
	virtual T inmultire(T a, T b) = 0;
	virtual T impartire(T a, T b) = 0;
};

template<typename T, typename Q>
class BugetOperation : public BugetInterface<T, Q> {
public:
	T adunare(T a, Q b) {
		return a + b;
	}

	T scadere(T a, T b) {
		return a - b;
	}

	T inmultire(T a, T b) {
		return a * b;
	}

	T impartire(T a, T b) {
		if (b != 0) {
			return a / b;
		}
		throw ExceptieCustom("Nu putem avea impartire la 0!");
	}
};

int main() {
	BugetInterface<int, int>* opInt = new BugetOperation<int, int>();
	cout << endl << opInt->adunare(250, 100);
	delete opInt;

	BugetInterface<double, double>* opDouble = new BugetOperation<double, double>();
	cout << endl << opDouble->inmultire(520.4, 1.5);
	delete opDouble;

	BugetInterface<double, int>* opDoubleInt = new BugetOperation<double, int>();
	cout << endl << opDoubleInt->adunare(758.25, 200);
	delete opDoubleInt;

	return 0;
}