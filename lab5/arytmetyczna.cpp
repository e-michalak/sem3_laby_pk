#include <iostream>
#include <stdexcept>
#include <utility>

template <typename T>
class Wskaznik {
    T* wsk;
public:
    explicit Wskaznik(T* p = nullptr) : wsk(p) {}
    ~Wskaznik() { delete wsk; }
    Wskaznik(Wskaznik&& i) noexcept : wsk(i.wsk) { i.wsk = nullptr; }
    Wskaznik& operator=(Wskaznik&& i) noexcept {
        if (this != &i) { delete wsk; wsk = i.wsk; i.wsk = nullptr; }
        return *this;
    }
    T* operator->() const {
        if (!wsk) throw std::runtime_error("Pusty wskaznik");
        return wsk;
    }
    explicit operator bool() const { return wsk != nullptr; }
};

template <typename T>
class Stos {
    struct Wezel {
        T w;
        Wskaznik<Wezel> n;
        Wezel(T val, Wskaznik<Wezel> nast) : w(std::move(val)), n(std::move(nast)) {}
    };
    Wskaznik<Wezel> gora;
public:
    void odloz(T val) { gora = Wskaznik<Wezel>(new Wezel(std::move(val), std::move(gora))); }
    bool pusty() const { return !gora; }
    T zdejmij() {
        if (!gora) throw std::out_of_range("Pusty stos");
        T val = std::move(gora->w);
        gora = std::move(gora->n);
        return val;
    }
};

class Srednia {
    Stos<double> liczby;
    Srednia() = default;
public:
    static Srednia& instancja() { static Srednia s; return s; }
    void dodaj(double x) { liczby.odloz(x); }
    double oblicz() {
        if (liczby.pusty()) throw std::runtime_error("Brak liczb");
        double suma = 0;
        int ile = 0;
        while (!liczby.pusty()) { suma += liczby.zdejmij(); ++ile; }
        return suma / ile;
    }
};

int main() {
    try {
        auto& s = Srednia::instancja();
        s.dodaj(4); s.dodaj(6); s.dodaj(10);
        std::cout << s.oblicz() << "\n";
    } catch (const std::exception& e) { std::cerr << e.what() << "\n"; }
}
