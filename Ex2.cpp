#include <iostream>
#include <stdexcept>
using namespace std;

class File {
private:
    struct Noeud {
        int valeur;
        Noeud* suivant;
        Noeud(int v) : valeur(v), suivant(nullptr) {}
    };
    Noeud* debut;
    Noeud* fin;
public:
    File() : debut(nullptr), fin(nullptr) {}
    ~File() {
        while (!estVide()) defiler();
    }
    void enfiler(int valeur) {
        Noeud* n = new Noeud(valeur);
        if (!fin) debut = fin = n;
        else { fin->suivant = n; fin = n; }
    }
    int defiler() {
        if (estVide()) throw runtime_error("File vide");
        Noeud* tmp = debut;
        int v = tmp->valeur;
        debut = debut->suivant;
        if (!debut) fin = nullptr;
        delete tmp;
        return v;
    }
    bool estVide() const { return debut == nullptr; }
    bool estPleine() const { return false; }
};

int main() {
    File f;
    int choix, val;
    while (true) {
        cout << "1.Enfiler 2.Defiler 3.Quitter: ";
        cin >> choix;
        if (choix == 1) { cin >> val; f.enfiler(val); }
        else if (choix == 2) {
            try { cout << "Defile: " << f.defiler() << endl; }
            catch (exception& e) { cout << e.what() << endl; }
        } else break;
    }
}
