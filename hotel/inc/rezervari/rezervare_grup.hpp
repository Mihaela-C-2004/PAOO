#ifndef REZERVARE_GRUP_HPP
#define REZERVARE_GRUP_HPP

#include <camere/camera.hpp>
#include <memory>
#include <string>

namespace hotel {
namespace rezervari {

// Item 14: NUMARAREA REFERINTELOR.
// Mai multe persoane dintr-un grup impart aceeasi camera.
// Rezervarea poate fi copiata; camera este eliberata abia cand
// pleaca ULTIMA persoana (cand ultima copie este distrusa).
//
// Nu scriem destructor, copy constructor sau operator=:
// shared_ptr numara copiile si apeleaza "deleter-ul" la final.
class RezervareGrup
{
public:
    RezervareGrup(camere::Camera& camera, const std::string& persoana);

    // Alta persoana din grup intra pe aceeasi rezervare
    RezervareGrup(const RezervareGrup& other, const std::string& persoana);

    long numarPersoane() const;
    void afiseaza() const;

private:
    std::shared_ptr<camere::Camera> camera_;
    std::string                     persoana_;
};

} // namespace rezervari
} // namespace hotel

#endif
