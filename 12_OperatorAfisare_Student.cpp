#include<iostream>
#include<string>

using namespace std;

//Operatorii << (afisare) si >> (citire) ca functii friend

class Student {
private:
	const int id;
	string nume;
	int anStudiu;
	int nrNote;
	int* note;
public:
	static int nrStudenti;

	Student() :id(++nrStudenti) {
		this->nume = "Necunoscut";
		this->anStudiu = 1;
		this->nrNote = 0;
		this->note = nullptr;
	}

	Student(string nume, int anStudiu, int nrNote, int* note) :id(++nrStudenti) {
		this->nume = nume;
		this->anStudiu = anStudiu;
		this->nrNote = nrNote;
		this->note = new int[nrNote];
		for (int i = 0; i < nrNote; i++) {
			this->note[i] = note[i];
		}
	}

	Student(const Student& copie) :id(++nrStudenti) {
		this->nume = copie.nume;
		this->anStudiu = copie.anStudiu;
		this->nrNote = copie.nrNote;
		this->note = nullptr;
		if (copie.note != nullptr) {
			this->note = new int[copie.nrNote];
			for (int i = 0; i < copie.nrNote; i++) {
				this->note[i] = copie.note[i];
			}
		}
	}

	float medie() const {
		if (this->nrNote == 0) {
			return 0;
		}
		float suma = 0;
		for (int i = 0; i < this->nrNote; i++) {
			suma += this->note[i];
		}
		return suma / this->nrNote;
	}

	~Student() {
		if (this->note != nullptr) {
			delete[] this->note;
		}
	}

	friend ostream& operator<<(ostream& out, const Student& s);
	friend istream& operator>>(istream& in, Student& s);
};

int Student::nrStudenti = 0;

ostream& operator<<(ostream& out, const Student& s) {
	out << endl << "-------------------------";
	out << endl << "Id: " << s.id;
	out << endl << "Nume: " << s.nume;
	out << endl << "An de studiu: " << s.anStudiu;
	out << endl << "Note: ";
	for (int i = 0; i < s.nrNote; i++) {
		out << s.note[i] << " ";
	}
	out << endl << "Media: " << s.medie();
	return out;
}

istream& operator>>(istream& in, Student& s) {
	cout << endl << "Nume: ";
	in >> s.nume;

	cout << "An de studiu: ";
	in >> s.anStudiu;

	cout << "Numar note: ";
	in >> s.nrNote;

	if (s.note != nullptr) {
		delete[] s.note;
		s.note = nullptr;
	}

	if (s.nrNote > 0) {
		s.note = new int[s.nrNote];
		for (int i = 0; i < s.nrNote; i++) {
			cout << "nota[" << i << "]: ";
			in >> s.note[i];
		}
	}
	else {
		s.nrNote = 0;
	}
	return in;
}

int main() {
	Student s1;
	cout << s1;

	int note[] = { 9, 8, 10, 7 };
	Student s2("Lavinia", 2, 4, note);
	cout << s2;

	Student s3 = s2;
	cout << s3 << endl << "(copie a lui s2)";

	//pentru ca returnam ostream&, putem inlantui afisarile
	cout << s1 << s2;

	Student s4;
	cout << endl << "Introduceti datele unui student:";
	cin >> s4;
	cout << s4;

	cout << endl << "Numar studenti: " << Student::nrStudenti;

	return 0;
}
