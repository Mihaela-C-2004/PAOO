#ifndef AFISABIL_HPP
#define AFISABIL_HPP

#include <ostream>

namespace hotel {
namespace interfete {

// INTERFATA: contine doar functii pur virtuale si un destructor virtual.
// Orice clasa care o implementeaza poate fi afisata cu operatorul <<.
class IAfisabil
{
public:
    virtual void afiseaza(std::ostream& out) const = 0;   // pur virtuala
    virtual ~IAfisabil() {}
};

// Supraincarcarea operatorului << pentru ORICE obiect IAfisabil.
// Apelul afiseaza() este virtual, deci se executa varianta clasei reale.
inline std::ostream& operator<<(std::ostream& out, const IAfisabil& obiect)
{
    obiect.afiseaza(out);
    return out;
}

} // namespace interfete
} // namespace hotel

#endif
