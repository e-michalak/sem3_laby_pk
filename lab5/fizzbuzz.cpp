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

class Program {
    Stos<int> dane;
    Program() = default;
public:
    static Program& instancja() { static Program p; return p; }
    void uruchom(int n) {
        for (int i = n; i >= 1; --i) dane.odloz(i);
        while (!dane.pusty()) {
            int x = dane.zdejmij();
            if (x % 15 == 0) std::cout << "FizzBuzz\n";
            else if (x % 3 == 0) std::cout << "Fizz\n";
            else if (x % 5 == 0) std::cout << "Buzz\n";
            else std::cout << x << "\n";
        }
    }
};

int main() {
    try { Program::instancja().uruchom(20); }
    catch (const std::exception& e) { std::cerr << e.what() << "\n"; }
}
