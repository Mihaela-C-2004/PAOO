#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <interfete/afisabil.hpp>
#include <string>

namespace hotel {
namespace camere {

// Clasa ABSTRACTA: are functii pur virtuale, deci nu se poate crea
// direct un obiect Camera, doar obiecte din clasele derivate.
class Camera : public interfete::IAfisabil
{
public:
    explicit Camera(int numar);
    virtual ~Camera();                          // virtual: Camera este clasa de baza

    // O camera fizica este unica: nu are sens sa fie copiata
    Camera(const Camera&) = delete;
    Camera& operator=(const Camera&) = delete;

    // Functii PUR virtuale: fiecare tip de camera le implementeaza
    virtual double pretPeNoapte() const = 0;
    virtual std::string tip() const = 0;

    // Functie VIRTUALA cu implementare implicita (poate fi suprascrisa)
    virtual double pretTotal(int nopti) const;

    // Din interfata IAfisabil
    void afiseaza(std::ostream& out) const override;

    int getNumar() const;
    bool esteOcupata() const;
    void ocupa();
    void elibereaza();

    // Cate obiecte Camera exista in acest moment (ca sa vedem memory leak-urile)
    static int camereInViata();

private:
    int  numar_;
    bool ocupata_;

    static int inViata_;
};

} // namespace camere
} // namespace hotel

#endif
