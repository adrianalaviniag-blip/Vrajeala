#include<iostream>
#include<string>
#include<vector>
#include<algorithm>

using namespace std;

//STL: std::vector, iteratori si algoritmi (sort, find_if, count_if)

class Comanda {
private:
	int numar;
	string bautura;
	string marime; //S, M, L
	float pret;
	bool laPachet;
public:
	Comanda(int numar, string bautura, string marime, float pret, bool laPachet)
		:numar(numar), bautura(bautura), marime(marime), pret(pret), laPachet(laPachet) {}

	float getPret() const {
		return this->pret;
	}

	string getBautura() const {
		return this->bautura;
	}

	bool esteLaPachet() const {
		return this->laPachet;
	}

	bool operator<(const Comanda& c) const {
		return this->pret < c.pret;
	}

	friend ostream& operator<<(ostream& out, const Comanda& c) {
		out << "#" << c.numar << " " << c.bautura << " (" << c.marime << ") "
			<< c.pret << " lei - " << (c.laPachet ? "TO GO" : "TO STAY");
		return out;
	}
};

void afisareComenzi(const vector<Comanda>& comenzi) {
	for (const Comanda& c : comenzi) {
		cout << endl << "  " << c;
	}
}

int main() {
	//vector de numere - operatii de baza
	vector<int> numere;
	numere.push_back(30);
	numere.push_back(10);
	numere.push_back(20);
	cout << endl << "Vectorul are " << numere.size() << " elemente";
	cout << endl << "Primul: " << numere[0] << ", ultimul: " << numere.back();

	sort(numere.begin(), numere.end());
	cout << endl << "Sortat: ";
	for (vector<int>::iterator it = numere.begin(); it != numere.end(); it++) {
		cout << *it << " ";
	}

	numere.pop_back();
	numere.insert(numere.begin(), 5);
	cout << endl << "Dupa pop_back si insert: ";
	for (int n : numere) {
		cout << n << " ";
	}

	//vector de obiecte
	vector<Comanda> comenzi;
	comenzi.push_back(Comanda(1, "Latte", "M", 16, true));
	comenzi.push_back(Comanda(2, "Espresso", "S", 9, false));
	comenzi.push_back(Comanda(3, "Cappuccino", "L", 18.5f, true));
	comenzi.push_back(Comanda(4, "Ceai", "M", 12, false));
	comenzi.push_back(Comanda(5, "Flat white", "M", 17, true));

	cout << endl << endl << "Comenzile zilei:";
	afisareComenzi(comenzi);

	float total = 0;
	for (const Comanda& c : comenzi) {
		total += c.getPret();
	}
	cout << endl << "Total incasat: " << total << " lei";

	int nrLaPachet = count_if(comenzi.begin(), comenzi.end(),
		[](const Comanda& c) { return c.esteLaPachet(); });
	cout << endl << "Comenzi TO GO: " << nrLaPachet;

	sort(comenzi.begin(), comenzi.end());
	cout << endl << endl << "Sortate dupa pret:";
	afisareComenzi(comenzi);

	vector<Comanda>::iterator gasit = find_if(comenzi.begin(), comenzi.end(),
		[](const Comanda& c) { return c.getBautura() == "Ceai"; });
	if (gasit != comenzi.end()) {
		cout << endl << "Am gasit comanda de ceai: " << *gasit;
	}

	//stergem comenzile mai ieftine de 15 lei
	comenzi.erase(remove_if(comenzi.begin(), comenzi.end(),
		[](const Comanda& c) { return c.getPret() < 15; }), comenzi.end());
	cout << endl << endl << "Doar comenzile de minim 15 lei:";
	afisareComenzi(comenzi);

	//cautam comanda cea mai scumpa cu max_element
	vector<Comanda>::iterator scumpa = max_element(comenzi.begin(), comenzi.end());
	if (scumpa != comenzi.end()) {
		cout << endl << "Cea mai scumpa comanda ramasa: " << *scumpa;
	}

	//parcurgere inversa cu reverse_iterator
	cout << endl << "In ordine inversa:";
	for (auto it = comenzi.rbegin(); it != comenzi.rend(); it++) {
		cout << endl << "  " << *it;
	}

	comenzi.clear();
	cout << endl << "Dupa clear, vectorul este gol: " << (comenzi.empty() ? "da" : "nu");

	return 0;
}
