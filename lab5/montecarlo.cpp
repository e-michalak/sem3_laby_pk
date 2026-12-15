#include <cstdlib>
#include <ctime>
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

class MonteCarlo {
    Stos<int> trafienia;
    MonteCarlo() { std::srand(std::time(nullptr)); }
public:
    static MonteCarlo& instancja() { static MonteCarlo mc; return mc; }
    double pi(int proba) {
        if (proba <= 0) throw std::invalid_argument("Zla liczba prob");
        for (int i = 0; i < proba; ++i) {
            double x = (double)std::rand() / RAND_MAX;
            double y = (double)std::rand() / RAND_MAX;
            trafienia.odloz(x * x + y * y <= 1.0 ? 1 : 0);
        }
        int w_srodku = 0;
        while (!trafienia.pusty()) w_srodku += trafienia.zdejmij();
        return 4.0 * w_srodku / proba;
    }
};

int main() {
    try { std::cout << MonteCarlo::instancja().pi(100000) << "\n"; }
    catch (const std::exception& e) { std::cerr << e.what() << "\n"; }
}
