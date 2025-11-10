#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

template<typename T>
class Pile {
private:
    vector<T> elements;
public:
    void empiler(T element) { elements.push_back(element); }
    T depiler() {
        if (estVide()) throw runtime_error("Pile vide");
        T val = elements.back();
        elements.pop_back();
        return val;
    }
    T sommet() const {
        if (estVide()) throw runtime_error("Pile vide");
        return elements.back();
    }
    bool estVide() const { return elements.empty(); }
    void inverser() {
        int n = elements.size();
        for (int i = 0; i < n/2; i++)
            swap(elements[i], elements[n - i - 1]);
    }
};

int main() {
    Pile<int> p;
    p.empiler(1);
    p.empiler(2);
    p.empiler(3);
    p.inverser();
    while (!p.estVide()) cout << p.depiler() << " ";
    cout << endl;
    Pile<string> s;
    s.empiler("a");
    s.empiler("b");
    cout << s.sommet() << endl;
}
