#include <facturare/factura.hpp>
#include <cstring>
#include <iostream>
#include <stdexcept>

namespace hotel {
namespace facturare {

Factura::Factura(const char* client)
    : client_(new char[std::strlen(client) + 1]),
      sume_(nullptr),
      numar_(0)
{
    std::strcpy(client_, client);
    std::cout << "  [Factura] Constructor: " << client_ << std::endl;
}

// Copy constructor: copiere in ADANCIME (memorie noua pentru nume si sume)
Factura::Factura(const Factura& other)
    : client_(new char[std::strlen(other.client_) + 1]),
      sume_(other.numar_ > 0 ? new double[other.numar_] : nullptr),
      numar_(other.numar_)
{
    std::strcpy(client_, other.client_);
    for (int i = 0; i < numar_; i++) {
        sume_[i] = other.sume_[i];
    }
    std::cout << "  [Factura] Copy constructor: " << client_ << std::endl;
}

// Move constructor: preia pointerii, sursa ramane goala
Factura::Factura(Factura&& other) noexcept
    : client_(other.client_),
      sume_(other.sume_),
      numar_(other.numar_)
{
    other.client_ = nullptr;
    other.sume_ = nullptr;
    other.numar_ = 0;
    std::cout << "  [Factura] Move constructor: " << client_ << std::endl;
}

Factura::~Factura()
{
    std::cout << "  [Factura] Destructor: " << (client_ != nullptr ? client_ : "(mutata)")
              << std::endl;
    elibereaza();
}

// Copy assignment: verifica auto-atribuirea, aloca INTAI, sterge DUPA
Factura& Factura::operator=(const Factura& other)
{
    std::cout << "  [Factura] Copy assignment" << std::endl;
    if (this == &other) {
        return *this;
    }
    char* clientNou = new char[std::strlen(other.client_) + 1];
    double* sumeNoi = (other.numar_ > 0) ? new double[other.numar_] : nullptr;
    std::strcpy(clientNou, other.client_);
    for (int i = 0; i < other.numar_; i++) {
        sumeNoi[i] = other.sume_[i];
    }

    elibereaza();
    client_ = clientNou;
    sume_ = sumeNoi;
    numar_ = other.numar_;
    return *this;
}

// Move assignment: sterge ce are, preia resursele lui other
Factura& Factura::operator=(Factura&& other) noexcept
{
    std::cout << "  [Factura] Move assignment" << std::endl;
    if (this == &other) {
        return *this;
    }
    elibereaza();
    client_ = other.client_;
    sume_ = other.sume_;
    numar_ = other.numar_;
    other.client_ = nullptr;
    other.sume_ = nullptr;
    other.numar_ = 0;
    return *this;
}

// Adauga o suma: vectorul este realocat cu un loc in plus
Factura& Factura::operator+=(double suma)
{
    double* sumeNoi = new double[numar_ + 1];
    for (int i = 0; i < numar_; i++) {
        sumeNoi[i] = sume_[i];
    }
    sumeNoi[numar_] = suma;
    delete[] sume_;
    sume_ = sumeNoi;
    numar_++;
    return *this;
}

double Factura::operator[](int index) const
{
    if (index < 0 || index >= numar_) {
        throw std::out_of_range("index invalid pe factura");
    }
    return sume_[index];
}

int Factura::numarSume() const
{
    return numar_;
}

double Factura::total() const
{
    double suma = 0;
    for (int i = 0; i < numar_; i++) {
        suma += sume_[i];
    }
    return suma;
}

void Factura::afiseaza(std::ostream& out) const
{
    if (client_ == nullptr) {
        out << "Factura goala (a fost mutata)";
        return;
    }
    out << "Factura " << client_ << ": " << numar_ << " sume, total " << total()
        << " lei  [sume la adresa " << static_cast<void*>(sume_) << "]";
}

void Factura::elibereaza()
{
    delete[] client_;
    delete[] sume_;
    client_ = nullptr;
    sume_ = nullptr;
    numar_ = 0;
}

} // namespace facturare
} // namespace hotel
