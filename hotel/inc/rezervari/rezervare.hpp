#ifndef REZERVARE_HPP
#define REZERVARE_HPP

#include <camere/camera.hpp>
#include <string>

namespace hotel {
namespace rezervari {

// Item 13 (RAII): constructorul OCUPA camera, destructorul o ELIBEREAZA.
// Camera nu poate ramane ocupata din greseala, nici la return, nici la exceptie.
//
// Item 14: doua rezervari pentru aceeasi camera nu au sens, deci:
//  - copierea este INTERZISA (= delete)
//  - proprietatea se poate TRANSFERA (move constructor + move assignment)
class Rezervare
{
public:
    Rezervare(camere::Camera& camera, const std::string& client);
    ~Rezervare();

    Rezervare(const Rezervare&) = delete;
    Rezervare& operator=(const Rezervare&) = delete;

    Rezervare(Rezervare&& other) noexcept;
    Rezervare& operator=(Rezervare&& other) noexcept;

    bool esteActiva() const;
    void afiseaza() const;

private:
    void elibereaza();

private:
    camere::Camera* camera_;   // nullptr dupa ce rezervarea a fost mutata
    std::string     client_;
};

} // namespace rezervari
} // namespace hotel

#endif
