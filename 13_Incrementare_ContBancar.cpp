#include<iostream>
#include<string>

using namespace std;

//Operatorii ++ (pre si post), -- si operatorul de cast

class ContBancar {
private:
	const int id;
	string titular;
	float sold;
	int nrTranzactii;
	float* tranzactii;
public:
	static int nrConturi;

	ContBancar() :id(++nrConturi) {
		this->titular = "Titular necunoscut";
		this->sold = 0;
		this->nrTranzactii = 0;
		this->tranzactii = nullptr;
	}

	ContBancar(string titular, float sold) :id(++nrConturi) {
		this->titular = titular;
		this->sold = sold;
		this->nrTranzactii = 0;
		this->tranzactii = nullptr;
	}

	ContBancar(const ContBancar& copie) :id(copie.id) {
		this->titular = copie.titular;
		this->sold = copie.sold;
		this->nrTranzactii = copie.nrTranzactii;
		this->tranzactii = nullptr;
		if (copie.tranzactii != nullptr) {
			this->tranzactii = new float[copie.nrTranzactii];
			for (int i = 0; i < copie.nrTranzactii; i++) {
				this->tranzactii[i] = copie.tranzactii[i];
			}
		}
	}

	void adaugaTranzactie(float suma) {
		float* copie = new float[this->nrTranzactii + 1];
		for (int i = 0; i < this->nrTranzactii; i++) {
			copie[i] = this->tranzactii[i];
		}
		copie[this->nrTranzactii] = suma;
		if (this->tranzactii != nullptr) {
			delete[] this->tranzactii;
		}
		this->tranzactii = copie;
		this->nrTranzactii++;
		this->sold += suma;
	}

	//preincrementare: ++cont -> adauga 1 leu si returneaza obiectul modificat
	ContBancar& operator++() {
		this->sold++;
		return *this;
	}

	//postincrementare: cont++ -> returneaza obiectul de dinainte de modificare
	ContBancar operator++(int) {
		ContBancar copie = *this;
		this->sold++;
		return copie;
	}

	//predecrementare
	ContBancar& operator--() {
		if (this->sold >= 1) {
			this->sold--;
		}
		return *this;
	}

	//cast explicit la float -> soldul
	explicit operator float() {
		return this->sold;
	}

	//cast implicit la int -> numarul de tranzactii
	operator int() {
		return this->nrTranzactii;
	}

	void afisare() {
		cout << endl << "Cont " << this->id << " (" << this->titular << "): sold "
			<< this->sold << " lei, " << this->nrTranzactii << " tranzactii";
	}

	~ContBancar() {
		if (this->tranzactii != nullptr) {
			delete[] this->tranzactii;
		}
	}
};

int ContBancar::nrConturi = 0;

int main() {
	ContBancar c1("Gheorghe Lavinia", 100);
	c1.afisare();

	ContBancar c2 = c1++; //c2 primeste valoarea veche
	cout << endl << "Dupa c2 = c1++:";
	c1.afisare();
	c2.afisare();

	ContBancar c3 = ++c1; //c3 primeste valoarea noua
	cout << endl << "Dupa c3 = ++c1:";
	c1.afisare();
	c3.afisare();

	--c1;
	cout << endl << "Dupa --c1:";
	c1.afisare();

	c1.adaugaTranzactie(250.5f);
	c1.adaugaTranzactie(-40);
	c1.afisare();

	float sold = (float)c1; //cast explicit
	cout << endl << "Soldul prin cast: " << sold;

	int tranzactii = c1; //cast implicit
	cout << endl << "Numarul de tranzactii prin cast: " << tranzactii;

	ContBancar contGol;
	--contGol; //soldul nu scade sub 0
	contGol.afisare();

	return 0;
}
