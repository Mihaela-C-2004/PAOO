#include <camere/camera.hpp>
#include <iostream>

namespace hotel {
namespace camere {

int Camera::inViata_ = 0;

Camera::Camera(int numar)
    : numar_(numar),
      ocupata_(false)
{
    inViata_++;
    std::cout << "  [Camera " << numar_ << "] Constructor" << std::endl;
}

Camera::~Camera()
{
    inViata_--;
    std::cout << "  [Camera " << numar_ << "] Destructor" << std::endl;
}

double Camera::pretTotal(int nopti) const
{
    return pretPeNoapte() * nopti;   // apel virtual: pretul clasei reale
}

void Camera::afiseaza(std::ostream& out) const
{
    out << tip() << " " << numar_ << " (" << pretPeNoapte() << " lei/noapte, "
        << (ocupata_ ? "ocupata" : "libera") << ")";
}

int Camera::getNumar() const
{
    return numar_;
}

bool Camera::esteOcupata() const
{
    return ocupata_;
}

void Camera::ocupa()
{
    ocupata_ = true;
    std::cout << "  [Camera " << numar_ << "] a fost OCUPATA" << std::endl;
}

void Camera::elibereaza()
{
    ocupata_ = false;
    std::cout << "  [Camera " << numar_ << "] a fost ELIBERATA" << std::endl;
}

int Camera::camereInViata()
{
    return inViata_;
}

} // namespace camere
} // namespace hotel
