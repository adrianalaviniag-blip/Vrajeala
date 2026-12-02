#include<iostream>
#include<string>
#include<map>
#include<set>
#include<list>

using namespace std;

//STL: map (cheie -> valoare), set (elemente unice, sortate) si list

class Meniu {
private:
	string numeLocal;
	map<string, float> preturi;       //produs -> pret
	map<string, int> vanzari;         //produs -> bucati vandute
public:
	Meniu(string numeLocal) :numeLocal(numeLocal) {}

	void adaugaProdus(string produs, float pret) {
		this->preturi[produs] = pret;
		this->vanzari[produs] = 0;
	}

	void modificaPret(string produs, float pretNou) {
		if (this->preturi.find(produs) != this->preturi.end()) {
			this->preturi[produs] = pretNou;
		}
		else {
			cout << endl << "Produsul " << produs << " nu exista in meniu!";
		}
	}

	void vinde(string produs, int bucati) {
		if (this->preturi.count(produs) == 0) {
			throw "Produs inexistent!";
		}
		this->vanzari[produs] += bucati;
	}

	float incasariTotale() {
		float total = 0;
		for (auto& pereche : this->vanzari) {
			total += pereche.second * this->preturi[pereche.first];
		}
		return total;
	}

	string celMaiVandut() {
		string produs = "";
		int maxim = -1;
		for (auto& pereche : this->vanzari) {
			if (pereche.second > maxim) {
				maxim = pereche.second;
				produs = pereche.first;
			}
		}
		return produs;
	}

	void stergeProdus(string produs) {
		this->preturi.erase(produs);
		this->vanzari.erase(produs);
	}

	void afisare() {
		cout << endl << "Meniul de la " << this->numeLocal << " (ordonat alfabetic):";
		for (map<string, float>::iterator it = this->preturi.begin(); it != this->preturi.end(); it++) {
			cout << endl << "  " << it->first << " - " << it->second << " lei, vandute: "
				<< this->vanzari[it->first];
		}
	}
};

int main() {
	Meniu meniu("Cafeneaua Lavinia");
	meniu.adaugaProdus("Latte", 16);
	meniu.adaugaProdus("Espresso", 9);
	meniu.adaugaProdus("Croissant", 11);
	meniu.adaugaProdus("Cheesecake", 19);
	meniu.afisare();

	meniu.vinde("Latte", 12);
	meniu.vinde("Espresso", 20);
	meniu.vinde("Croissant", 7);
	try {
		meniu.vinde("Pizza", 1);
	}
	catch (const char* mesaj) {
		cout << endl << "Eroare: " << mesaj;
	}

	meniu.modificaPret("Espresso", 10);
	meniu.modificaPret("Ciocolata calda", 14);
	meniu.afisare();

	cout << endl << "Incasari totale: " << meniu.incasariTotale() << " lei";
	cout << endl << "Cel mai vandut: " << meniu.celMaiVandut();

	meniu.stergeProdus("Cheesecake");
	meniu.afisare();

	//set - clientii unici ai zilei (duplicatele sunt ignorate automat)
	set<string> clienti;
	clienti.insert("Ana");
	clienti.insert("Mihai");
	clienti.insert("Ana");
	clienti.insert("Bogdan");
	cout << endl << endl << "Clienti unici (" << clienti.size() << "): ";
	for (const string& c : clienti) {
		cout << c << " ";
	}

	//list - comenzi in asteptare, adaugam la ambele capete
	list<string> asteptare;
	asteptare.push_back("Latte");
	asteptare.push_back("Espresso");
	asteptare.push_front("Comanda urgenta: Ceai");
	cout << endl << "Comenzi in asteptare: ";
	for (const string& c : asteptare) {
		cout << c << "; ";
	}
	asteptare.pop_front();
	cout << endl << "Dupa ce am servit prima comanda raman " << asteptare.size();

	return 0;
}
