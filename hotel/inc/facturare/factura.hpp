#ifndef FACTURA_HPP
#define FACTURA_HPP

#include <interfete/afisabil.hpp>

namespace hotel {
namespace facturare {

// Factura unui client: numele si lista de sume sunt pe heap.
//
// Item 14: COPIERE IN ADANCIME - fiecare copie are propriile sume.
// Supraincarcarea operatorilor: =, = (move), +=, [], << (prin IAfisabil).
class Factura : public interfete::IAfisabil
{
public:
    explicit Factura(const char* client);
    Factura(const Factura& other);                  // copy constructor
    Factura(Factura&& other) noexcept;              // move constructor
    ~Factura() override;

    Factura& operator=(const Factura& other);       // copy assignment
    Factura& operator=(Factura&& other) noexcept;   // move assignment

    Factura& operator+=(double suma);               // adauga o suma pe factura
    double operator[](int index) const;             // a index-a suma

    int numarSume() const;
    double total() const;

    void afiseaza(std::ostream& out) const override;

private:
    void elibereaza();

private:
    char*   client_;   // pe heap
    double* sume_;     // vector pe heap
    int     numar_;
};

} // namespace facturare
} // namespace hotel

#endif
