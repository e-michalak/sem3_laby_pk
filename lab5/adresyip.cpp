#include <cctype>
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

class WalidatorIP {
    Stos<std::string> adresy;
    WalidatorIP() = default;
    bool poprawne(const std::string& ip) const {
        if (ip.empty() || ip.back() == '.') return false;
        std::stringstream ss(ip);
        std::string czesc;
        int ile = 0;
        while (std::getline(ss, czesc, '.')) {
            if (czesc.empty()) return false;
            for (char c : czesc) if (!std::isdigit((unsigned char)c)) return false;
            int n = std::stoi(czesc);
            if (n < 0 || n > 255) return false;
            ++ile;
        }
        return ile == 4;
    }
public:
    static WalidatorIP& instancja() { static WalidatorIP w; return w; }
    void dodaj(std::string ip) { adresy.odloz(std::move(ip)); }
    void sprawdz() {
        if (adresy.pusty()) throw std::runtime_error("Brak adresow");
        while (!adresy.pusty()) {
            std::string ip = adresy.zdejmij();
            std::cout << ip << " -> " << (poprawne(ip) ? "OK" : "BLEDNY") << "\n";
        }
    }
};

int main() {
    try {
        auto& w = WalidatorIP::instancja();
        w.dodaj("192.168.1.1"); w.dodaj("256.0.0.1"); w.dodaj("10.0.0.5");
        w.sprawdz();
    } catch (const std::exception& e) { std::cerr << e.what() << "\n"; }
}
