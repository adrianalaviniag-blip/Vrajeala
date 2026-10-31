#include<iostream>
#include<string>

using namespace std;

//Operatorul index [] si operatorul functie ()

class Playlist {
private:
	const int id;
	string nume;
	int nrMelodii;
	int* durate; //in secunde
public:
	static int nrPlaylisturi;

	Playlist() :id(++nrPlaylisturi) {
		this->nume = "Playlist nou";
		this->nrMelodii = 0;
		this->durate = nullptr;
	}

	Playlist(string nume, int nrMelodii, int* durate) :id(++nrPlaylisturi) {
		this->nume = nume;
		this->nrMelodii = nrMelodii;
		this->durate = new int[nrMelodii];
		for (int i = 0; i < nrMelodii; i++) {
			this->durate[i] = durate[i];
		}
	}

	Playlist(const Playlist& copie) :id(++nrPlaylisturi) {
		this->nume = copie.nume;
		this->nrMelodii = copie.nrMelodii;
		this->durate = nullptr;
		if (copie.durate != nullptr) {
			this->durate = new int[copie.nrMelodii];
			for (int i = 0; i < copie.nrMelodii; i++) {
				this->durate[i] = copie.durate[i];
			}
		}
	}

	int getNrMelodii() {
		return this->nrMelodii;
	}

	//operatorul index - returnam prin referinta ca sa putem si modifica
	int& operator[](int index) {
		if (index >= 0 && index < this->nrMelodii) {
			return this->durate[index];
		}
		throw "Index in afara playlistului!";
	}

	//operatorul functie - durata totala a primelor n melodii
	int operator()(int n) {
		if (n > this->nrMelodii) {
			n = this->nrMelodii;
		}
		int total = 0;
		for (int i = 0; i < n; i++) {
			total += this->durate[i];
		}
		return total;
	}

	//operatorul functie fara parametri - durata totala
	int operator()() {
		return (*this)(this->nrMelodii);
	}

	void afisareDurata(int secunde) {
		cout << secunde / 60 << ":";
		if (secunde % 60 < 10) {
			cout << "0";
		}
		cout << secunde % 60;
	}

	void afisare() {
		cout << endl << "-------------------------";
		cout << endl << "Playlist " << this->id << ": " << this->nume;
		for (int i = 0; i < this->nrMelodii; i++) {
			cout << endl << "  Melodia " << i + 1 << " - ";
			afisareDurata(this->durate[i]);
		}
		cout << endl << "Durata totala: ";
		afisareDurata((*this)());
	}

	~Playlist() {
		if (this->durate != nullptr) {
			delete[] this->durate;
		}
	}
};

int Playlist::nrPlaylisturi = 0;

int main() {
	int durate[] = { 215, 187, 242, 301 };
	Playlist p1("Dimineata la cafenea", 4, durate);
	p1.afisare();

	cout << endl << "A doua melodie are " << p1[1] << " secunde";

	p1[1] = 200; //modificare prin operatorul []
	cout << endl << "Dupa modificare: " << p1[1] << " secunde";

	cout << endl << "Primele 2 melodii dureaza " << p1(2) << " secunde";
	cout << endl << "Tot playlistul dureaza " << p1() << " secunde";

	try {
		cout << endl << p1[10];
	}
	catch (const char* mesaj) {
		cout << endl << "Eroare: " << mesaj;
	}

	Playlist p2 = p1;
	p2[0] = 60;
	p1.afisare();
	p2.afisare();

	return 0;
}
