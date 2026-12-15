#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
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

class Skroty {
    Stos<std::string> slowa;
    Skroty() = default;
    std::string rozwin(const std::string& s) const {
        if (s == "np.") return "na przyklad";
        if (s == "tzn.") return "to znaczy";
        if (s == "itd.") return "i tak dalej";
        if (s == "ul.") return "ulica";
        if (s == "dr") return "doktor";
        return s;
    }
public:
    static Skroty& instancja() { static Skroty s; return s; }
    void wczytaj(const std::string& tekst) {
        if (tekst.empty()) throw std::invalid_argument("Pusty tekst");
        std::stringstream ss(tekst);
        std::string s;
        Stos<std::string> odwrotny;
        while (ss >> s) odwrotny.odloz(s);
        while (!odwrotny.pusty()) slowa.odloz(odwrotny.zdejmij());
    }
    std::string przetworz() {
        if (slowa.pusty()) throw std::runtime_error("Brak tekstu");
        std::string wynik;
        while (!slowa.pusty()) {
            std::string el = rozwin(slowa.zdejmij());
            for (auto it = el.begin(); it != el.end(); ++it) wynik.push_back(*it);
            if (!slowa.pusty()) wynik.push_back(' ');
        }
        return wynik;
    }
};

int main() {
    try {
        auto& s = Skroty::instancja();
        s.wczytaj("Spotkanie z dr Kowalskim przy ul. Polnej np. rano itd.");
        std::cout << s.przetworz() << "\n";
    } catch (const std::exception& e) { std::cerr << e.what() << "\n"; }
}
