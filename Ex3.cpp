#include <iostream>
#include <vector>
#include <list>
#include <string>
using namespace std;

class TableHachage {
private:
    vector<list<pair<int, string>>> table;
    int taille_table;
    int hachage(int cle) const { return cle % taille_table; }
public:
    TableHachage(int t = 10) : taille_table(t), table(t) {}
    void inserer(int cle, string valeur) {
        int index = hachage(cle);
        for (auto& p : table[index])
            if (p.first == cle) { p.second = valeur; return; }
        table[index].push_back({cle, valeur});
    }
    string rechercher(int cle) {
        int index = hachage(cle);
        for (auto& p : table[index])
            if (p.first == cle) return p.second;
        return "Non trouve";
    }
    void supprimer(int cle) {
        int index = hachage(cle);
        table[index].remove_if([&](auto& p){ return p.first == cle; });
    }
    void afficher() {
        for (int i = 0; i < taille_table; i++) {
            cout << i << ": ";
            for (auto& p : table[i])
                cout << "(" << p.first << "," << p.second << ") ";
            cout << endl;
        }
    }
};

int main() {
    TableHachage th(5);
    th.inserer(1, "A");
    th.inserer(6, "B");
    th.inserer(11, "C");
    th.afficher();
    cout << th.rechercher(6) << endl;
    th.supprimer(6);
    th.afficher();
}
