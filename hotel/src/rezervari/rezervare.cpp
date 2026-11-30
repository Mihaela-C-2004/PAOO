#include <rezervari/rezervare.hpp>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace hotel {
namespace rezervari {

// Resursa (camera) este preluata IMEDIAT de obiectul care o gestioneaza
Rezervare::Rezervare(camere::Camera& camera, const std::string& client)
    : camera_(&camera),
      client_(client)
{
    if (camera.esteOcupata()) {
        throw std::runtime_error("camera " + std::to_string(camera.getNumar()) +
                                 " este deja ocupata");
    }
    camera_->ocupa();
    std::cout << "  [Rezervare] Constructor: " << client_ << " -> camera "
              << camera_->getNumar() << std::endl;
}

// Destructorul elibereaza resursa automat
Rezervare::~Rezervare()
{
    if (camera_ == nullptr) {
        std::cout << "  [Rezervare] Destructor: rezervare mutata, nu eliberez nimic" << std::endl;
        return;
    }
    std::cout << "  [Rezervare] Destructor: " << client_ << " pleaca" << std::endl;
    elibereaza();
}

// Move constructor: preia camera, sursa ramane fara camera
Rezervare::Rezervare(Rezervare&& other) noexcept
    : camera_(other.camera_),
      client_(std::move(other.client_))
{
    other.camera_ = nullptr;
    std::cout << "  [Rezervare] Move constructor: rezervarea a fost transferata" << std::endl;
}

// Move assignment: elibereaza camera curenta, apoi o preia pe cea din other
Rezervare& Rezervare::operator=(Rezervare&& other) noexcept
{
    std::cout << "  [Rezervare] Move assignment" << std::endl;
    if (this != &other) {
        elibereaza();
        camera_ = other.camera_;
        client_ = std::move(other.client_);
        other.camera_ = nullptr;
    }
    return *this;
}

void Rezervare::elibereaza()
{
    if (camera_ != nullptr) {
        camera_->elibereaza();
        camera_ = nullptr;
    }
}

bool Rezervare::esteActiva() const
{
    return camera_ != nullptr;
}

void Rezervare::afiseaza() const
{
    if (camera_ == nullptr) {
        std::cout << "    Rezervare goala (a fost mutata)" << std::endl;
        return;
    }
    std::cout << "    Rezervare: " << client_ << " -> " << *camera_ << std::endl;
}

} // namespace rezervari
} // namespace hotel
