#include<iostream>
#include<string>

using namespace std;

//Clase template: o stiva (LIFO) si o coada (FIFO) generice

template<typename T>
class Stiva {
private:
	T* elemente;
	int capacitate;
	int varf;
public:
	Stiva(int capacitate = 5) :capacitate(capacitate), varf(0) {
		this->elemente = new T[capacitate];
	}

	Stiva(const Stiva&) = delete; //nu permitem copierea stivei

	void push(T valoare) {
		if (this->varf == this->capacitate) {
			//dublam capacitatea cand stiva e plina
			T* nou = new T[this->capacitate * 2];
			for (int i = 0; i < this->varf; i++) {
				nou[i] = this->elemente[i];
			}
			delete[] this->elemente;
			this->elemente = nou;
			this->capacitate *= 2;
		}
		this->elemente[this->varf++] = valoare;
	}

	T pop() {
		if (this->esteGoala()) {
			throw "Stiva este goala!";
		}
		return this->elemente[--this->varf];
	}

	T top() const {
		if (this->varf == 0) {
			throw "Stiva este goala!";
		}
		return this->elemente[this->varf - 1];
	}

	bool esteGoala() const {
		return this->varf == 0;
	}

	int dimensiune() const {
		return this->varf;
	}

	~Stiva() {
		delete[] this->elemente;
	}
};

template<typename T>
class Coada {
private:
	T* elemente;
	int nr;
public:
	Coada() :elemente(nullptr), nr(0) {}

	void adauga(T valoare) {
		T* nou = new T[this->nr + 1];
		for (int i = 0; i < this->nr; i++) {
			nou[i] = this->elemente[i];
		}
		nou[this->nr++] = valoare;
		delete[] this->elemente;
		this->elemente = nou;
	}

	T scoate() {
		if (this->nr == 0) {
			throw "Coada este goala!";
		}
		T primul = this->elemente[0];
		for (int i = 1; i < this->nr; i++) {
			this->elemente[i - 1] = this->elemente[i];
		}
		this->nr--;
		return primul;
	}

	bool esteGoala() const {
		return this->nr == 0;
	}

	~Coada() {
		delete[] this->elemente;
	}
};

//verificam daca parantezele dintr-o expresie sunt corect inchise
bool paranteze(string expresie) {
	Stiva<char> s;
	for (char c : expresie) {
		if (c == '(') {
			s.push(c);
		}
		else if (c == ')') {
			if (s.esteGoala()) {
				return false;
			}
			s.pop();
		}
	}
	return s.esteGoala();
}

int main() {
	Stiva<int> numere(2);
	for (int i = 1; i <= 6; i++) {
		numere.push(i * 10);
	}
	cout << endl << "Stiva are " << numere.dimensiune() << " elemente, varful: " << numere.top();
	cout << endl << "Scoatem: ";
	while (!numere.esteGoala()) {
		cout << numere.pop() << " ";
	}

	try {
		numere.pop();
	}
	catch (const char* mesaj) {
		cout << endl << "Eroare: " << mesaj;
	}

	Coada<string> comenzi;
	comenzi.adauga("Latte");
	comenzi.adauga("Cappuccino");
	comenzi.adauga("Flat white");
	cout << endl << "Comenzi servite in ordinea sosirii: ";
	while (!comenzi.esteGoala()) {
		cout << comenzi.scoate() << "; ";
	}

	cout << endl << "(a+b)*(c-d) -> " << (paranteze("(a+b)*(c-d)") ? "corect" : "gresit");
	cout << endl << "((a+b) -> " << (paranteze("((a+b)") ? "corect" : "gresit");

	return 0;
}
