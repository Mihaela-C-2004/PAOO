#include <rezervari/rezervare_grup.hpp>
#include <iostream>

namespace hotel {
namespace rezervari {

// "Deleter": ce face shared_ptr cand dispare ultima copie.
// NU sterge camera (ea apartine hotelului), doar o elibereaza.
void elibereazaCameraGrup(camere::Camera* camera)
{
    std::cout << "  [RezervareGrup] A plecat ultima persoana din grup" << std::endl;
    camera->elibereaza();
}

RezervareGrup::RezervareGrup(camere::Camera& camera, const std::string& persoana)
    : camera_(&camera, elibereazaCameraGrup),   // shared_ptr cu deleter propriu
      persoana_(persoana)
{
    camera_->ocupa();
    std::cout << "  [RezervareGrup] " << persoana_ << " a facut rezervarea" << std::endl;
}

RezervareGrup::RezervareGrup(const RezervareGrup& other, const std::string& persoana)
    : camera_(other.camera_),                   // copie a shared_ptr: contorul creste
      persoana_(persoana)
{
    std::cout << "  [RezervareGrup] " << persoana_ << " s-a alaturat grupului" << std::endl;
}

long RezervareGrup::numarPersoane() const
{
    return camera_.use_count();
}

void RezervareGrup::afiseaza() const
{
    std::cout << "    " << persoana_ << " -> " << *camera_ << ", persoane in camera: "
              << numarPersoane() << std::endl;
}

} // namespace rezervari
} // namespace hotel
