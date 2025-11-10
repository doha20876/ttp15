#include <iostream>
using namespace std;

class Noeud {
public:
    int valeur;
    Noeud* suivant;
    Noeud(int v) : valeur(v), suivant(nullptr) {}
};

class ListeChainee {
private:
    Noeud* tete;
public:
    ListeChainee() : tete(nullptr) {}
    ~ListeChainee() {
        Noeud* courant = tete;
        while (courant) {
            Noeud* tmp = courant;
            courant = courant->suivant;
            delete tmp;
        }
    }
    void ajouterDebut(int valeur) {
        Noeud* n = new Noeud(valeur);
        n->suivant = tete;
        tete = n;
    }
    void ajouterFin(int valeur) {
        Noeud* n = new Noeud(valeur);
        if (!tete) { tete = n; return; }
        Noeud* courant = tete;
        while (courant->suivant) courant = courant->suivant;
        courant->suivant = n;
    }
    void supprimer(int valeur) {
        if (!tete) return;
        if (tete->valeur == valeur) {
            Noeud* tmp = tete;
            tete = tete->suivant;
            delete tmp;
            return;
        }
        Noeud* courant = tete;
        while (courant->suivant && courant->suivant->valeur != valeur)
            courant = courant->suivant;
        if (courant->suivant) {
            Noeud* tmp = courant->suivant;
            courant->suivant = tmp->suivant;
            delete tmp;
        }
    }
    void afficher() {
        Noeud* courant = tete;
        while (courant) {
            cout << courant->valeur << " ";
            courant = courant->suivant;
        }
        cout << endl;
    }
    int taille() {
        int c = 0;
        Noeud* courant = tete;
        while (courant) { c++; courant = courant->suivant; }
        return c;
    }
    class Iterateur {
        Noeud* courant;
    public:
        Iterateur(Noeud* n) : courant(n) {}
        bool hasNext() { return courant != nullptr; }
        int next() { int v = courant->valeur; courant = courant->suivant; return v; }
    };
    Iterateur iterateur() { return Iterateur(tete); }
};

int main() {
    ListeChainee l;
    l.ajouterDebut(3);
    l.ajouterFin(5);
    l.ajouterFin(7);
    l.supprimer(5);
    l.afficher();
    cout << l.taille() << endl;
    auto it = l.iterateur();
    while (it.hasNext()) cout << it.next() << " ";
}
