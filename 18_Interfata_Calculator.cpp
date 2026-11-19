#include<iostream>
#include<string>

using namespace std;

//Interfete: clase care au doar metode virtuale pure

class IAfisabil {
public:
	virtual void afisare() = 0;
	virtual ~IAfisabil() {}
};

class ICalculator {
public:
	virtual float adunare(float a, float b) = 0;
	virtual float scadere(float a, float b) = 0;
	virtual float inmultire(float a, float b) = 0;
	virtual float impartire(float a, float b) = 0;
	virtual ~ICalculator() {}
};

//o clasa poate implementa mai multe interfete
class CalculatorSimplu : public ICalculator, public IAfisabil {
protected:
	int nrOperatii;
	float ultimulRezultat;

	float salveaza(float rezultat) {
		this->nrOperatii++;
		this->ultimulRezultat = rezultat;
		return rezultat;
	}
public:
	CalculatorSimplu() :nrOperatii(0), ultimulRezultat(0) {}

	float adunare(float a, float b) override {
		return salveaza(a + b);
	}

	float scadere(float a, float b) override {
		return salveaza(a - b);
	}

	float inmultire(float a, float b) override {
		return salveaza(a * b);
	}

	float impartire(float a, float b) override {
		if (b == 0) {
			throw "Impartire la 0!";
		}
		return salveaza(a / b);
	}

	void afisare() override {
		cout << endl << "Calculator simplu: " << this->nrOperatii
			<< " operatii, ultimul rezultat = " << this->ultimulRezultat;
	}
};

class CalculatorStiintific : public CalculatorSimplu {
public:
	float putere(float baza, int exponent) {
		float rezultat = 1;
		for (int i = 0; i < exponent; i++) {
			rezultat *= baza;
		}
		return salveaza(rezultat);
	}

	long factorial(int n) {
		long rezultat = 1;
		for (int i = 2; i <= n; i++) {
			rezultat *= i;
		}
		salveaza((float)rezultat);
		return rezultat;
	}

	void afisare() override {
		cout << endl << "Calculator stiintific: " << this->nrOperatii
			<< " operatii, ultimul rezultat = " << this->ultimulRezultat;
	}
};

class Nota : public IAfisabil {
private:
	string materie;
	int valoare;
public:
	Nota(string materie, int valoare) :materie(materie), valoare(valoare) {}

	void afisare() override {
		cout << endl << "Nota la " << materie << ": " << valoare;
	}
};

void afiseazaTot(IAfisabil** elemente, int nr) {
	for (int i = 0; i < nr; i++) {
		elemente[i]->afisare();
	}
}

int main() {
	ICalculator* calc = new CalculatorSimplu();
	cout << endl << "3 + 4 = " << calc->adunare(3, 4);
	cout << endl << "10 / 4 = " << calc->impartire(10, 4);

	try {
		calc->impartire(5, 0);
	}
	catch (const char* mesaj) {
		cout << endl << "Eroare: " << mesaj;
	}

	CalculatorStiintific* stiintific = new CalculatorStiintific();
	cout << endl << "2 la puterea 10 = " << stiintific->putere(2, 10);
	cout << endl << "5! = " << stiintific->factorial(5);
	cout << endl << "7 * 6 = " << stiintific->inmultire(7, 6);

	Nota* nota = new Nota("POO", 9);

	IAfisabil* elemente[3];
	elemente[0] = dynamic_cast<IAfisabil*>(calc);
	elemente[1] = stiintific;
	elemente[2] = nota;
	afiseazaTot(elemente, 3);

	delete calc;
	delete stiintific;
	delete nota;

	return 0;
}
