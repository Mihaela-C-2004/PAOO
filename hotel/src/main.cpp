#include <camere/apartament.hpp>
#include <camere/camera.hpp>
#include <camere/camera_single.hpp>
#include <camere/fabrica_camere.hpp>
#include <facturare/factura.hpp>
#include <interfete/afisabil.hpp>
#include <rezervari/rezervare.hpp>
#include <rezervari/rezervare_grup.hpp>

#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace std;

// Declaratii "using": aducem doar numele de care avem nevoie din namespace-uri
using hotel::camere::Apartament;
using hotel::camere::Camera;
using hotel::camere::CameraSingle;
using hotel::camere::creeazaCamera;
using hotel::facturare::Factura;
using hotel::interfete::IAfisabil;
using hotel::rezervari::Rezervare;
using hotel::rezervari::RezervareGrup;

void titlu(const char* text)
{
    cout << endl << "========== " << text << " ==========" << endl;
}

// Simuleaza o eroare care apare in mijlocul unei operatii
void verificaPlata(double suma)
{
    if (suma <= 0) {
        throw runtime_error("plata invalida");
    }
}

// ---------------------------------------------------------------
// Item 13: Folosirea obiectelor pentru gestionarea resurselor
// ---------------------------------------------------------------

// GRESIT: ocupam camera manual si uitam sa o eliberam la un return
void checkInManual(Camera& camera, bool actValid)
{
    camera.ocupa();
    if (!actValid) {
        cout << "  Act de identitate invalid -> return (am uitat camera.elibereaza())" << endl;
        return;
    }
    camera.elibereaza();
}

// GRESIT: new fara obiect care sa faca delete; o exceptie sare peste delete
void camereTemporareManual()
{
    Camera* camera = new Apartament(201, 2);
    verificaPlata(0);          // arunca exceptie
    delete camera;             // NU se mai ajunge aici
}

// CORECT: unique_ptr face delete in destructor, chiar si la exceptie
void camereTemporareCuUniquePtr()
{
    unique_ptr<Camera> camera = creeazaCamera("apartament", 202);
    verificaPlata(0);          // arunca exceptie
}                              // destructorul lui unique_ptr sterge camera

void item13()
{
    titlu("Item 13: Obiecte care gestioneaza resursele");

    cout << "  a) FARA obiect care gestioneaza resursa:" << endl;
    CameraSingle camera101(101);
    checkInManual(camera101, false);
    cout << "  Camera 101 este ocupata? " << (camera101.esteOcupata() ? "DA" : "nu")
         << "  <-- resursa nu a fost eliberata" << endl;
    try {
        Rezervare r(camera101, "Ion");
    } catch (const exception& e) {
        cout << "  Ion nu poate rezerva: " << e.what() << endl;
    }

    int inainte = Camera::camereInViata();
    try {
        camereTemporareManual();
    } catch (const exception& e) {
        cout << "  Exceptie: " << e.what() << endl;
    }
    cout << "  Obiecte Camera pierdute (memory leak): " << Camera::camereInViata() - inainte
         << endl;

    cout << endl << "  b) CU obiecte care gestioneaza resursa (RAII):" << endl;
    CameraSingle camera102(102);
    try {
        Rezervare r(camera102, "Ana");
        verificaPlata(0);      // exceptie => destructorul lui r elibereaza camera
    } catch (const exception& e) {
        cout << "  Exceptie: " << e.what() << endl;
    }
    cout << "  Camera 102 este ocupata? " << (camera102.esteOcupata() ? "DA" : "nu")
         << "  <-- eliberata automat de destructor" << endl;

    inainte = Camera::camereInViata();
    try {
        camereTemporareCuUniquePtr();
    } catch (const exception& e) {
        cout << "  Exceptie: " << e.what() << endl;
    }
    cout << "  Obiecte Camera pierdute: " << Camera::camereInViata() - inainte
         << "  <-- unique_ptr a facut delete" << endl;
    cout << "  -- sfarsitul sectiunii --" << endl;
}

// ---------------------------------------------------------------
// Item 14: Comportamentul la copiere al claselor care gestioneaza resurse
// ---------------------------------------------------------------
void item14()
{
    titlu("Item 14: Copierea obiectelor care gestioneaza resurse");

    cout << "  a) Copiere INTERZISA (Rezervare):" << endl;
    // Rezervare copie = r;
    //     error: use of deleted function
    //     'hotel::rezervari::Rezervare::Rezervare(const hotel::rezervari::Rezervare&)'
    cout << "  Rezervare copie = r;  NU compileaza: doua rezervari ar elibera" << endl;
    cout << "  aceeasi camera de doua ori." << endl;

    cout << endl << "  b) Transfer de proprietate (move constructor):" << endl;
    CameraSingle camera103(103);
    Rezervare r1(camera103, "Maria");
    Rezervare r2 = std::move(r1);
    r1.afiseaza();
    r2.afiseaza();

    cout << endl << "  c) Numararea referintelor (RezervareGrup cu shared_ptr):" << endl;
    Apartament camera301(301, 3);
    {
        RezervareGrup ana(camera301, "Ana");
        {
            RezervareGrup ion(ana, "Ion");
            RezervareGrup maria(ana, "Maria");
            maria.afiseaza();
            cout << "  -- Ion si Maria pleaca --" << endl;
        }
        ana.afiseaza();
        cout << "  Camera este inca ocupata, Ana e inca acolo." << endl;
        cout << "  -- pleaca si Ana --" << endl;
    }
    cout << "  Camera 301 este ocupata? " << (camera301.esteOcupata() ? "DA" : "nu") << endl;

    cout << endl << "  d) Copiere in adancime (Factura):" << endl;
    Factura f1("Popescu");
    f1 += 450;
    Factura f2 = f1;
    f2 += 100;
    cout << "    " << f1 << endl;
    cout << "    " << f2 << endl;
    cout << "  Sumele sunt la adrese diferite: copia are resursa ei." << endl;
    cout << "  -- sfarsitul sectiunii --" << endl;
}

// ---------------------------------------------------------------
// 1. Supraincarcarea operatorilor
// ---------------------------------------------------------------
void supraincarcareOperatori()
{
    titlu("1. Supraincarcarea operatorilor");

    Factura a("Ionescu");
    cout << "  -- operator+= --" << endl;
    a += 200;
    a += 150;
    cout << "  -- operator<< --" << endl;
    cout << "    " << a << endl;

    cout << "  -- operator[] --" << endl;
    cout << "    a[0] = " << a[0] << ", a[1] = " << a[1] << endl;
    try {
        cout << a[5] << endl;
    } catch (const out_of_range& e) {
        cout << "    a[5]: " << e.what() << endl;
    }

    cout << endl << "  -- copy assignment: b = a; --" << endl;
    Factura b("Temporar");
    b = a;
    cout << "    a: " << a << endl;
    cout << "    b: " << b << endl;
    cout << "  Adrese diferite: b are propria copie a sumelor." << endl;

    cout << endl << "  -- move assignment: c = std::move(b); --" << endl;
    Factura c("Alt client");
    c = std::move(b);
    cout << "    b: " << b << endl;
    cout << "    c: " << c << endl;
    cout << "  c a preluat sumele lui b (aceeasi adresa), b a ramas goala." << endl;

    cout << endl << "  -- move assignment pentru Rezervare --" << endl;
    CameraSingle camera104(104);
    CameraSingle camera105(105);
    Rezervare dan(camera104, "Dan");
    Rezervare elena(camera105, "Elena");
    dan = std::move(elena);    // camera 104 este eliberata, dan preia camera 105
    dan.afiseaza();
    elena.afiseaza();
    cout << "  -- sfarsitul sectiunii --" << endl;
}

// ---------------------------------------------------------------
// 2. Mostenire, functii virtuale, pur virtuale, interfete
// ---------------------------------------------------------------
void mostenire()
{
    titlu("2. Mostenire, functii virtuale si interfete");

    // Camera camera(1);
    //     error: cannot declare variable 'camera' to be of abstract type
    cout << "  Camera camera(1);  NU compileaza: Camera este abstracta." << endl << endl;

    vector<unique_ptr<Camera>> camere;
    camere.push_back(creeazaCamera("single", 401));
    camere.push_back(creeazaCamera("apartament", 402));

    cout << endl << "  Apeluri virtuale prin pointeri la Camera, pentru 3 nopti:" << endl;
    for (size_t i = 0; i < camere.size(); i++) {
        cout << "    " << *camere[i] << " -> total " << camere[i]->pretTotal(3) << " lei"
             << endl;
    }
    cout << "  Apartament si-a suprascris pretTotal(): include taxa de curatenie." << endl;

    cout << endl << "  Interfata IAfisabil: obiecte fara legatura, afisate la fel:" << endl;
    Factura factura("Georgescu");
    factura += 600;
    vector<const IAfisabil*> deAfisat;
    deAfisat.push_back(camere[0].get());
    deAfisat.push_back(&factura);
    for (size_t i = 0; i < deAfisat.size(); i++) {
        cout << "    " << *deAfisat[i] << endl;
    }

    cout << endl << "  -- distrugere prin unique_ptr<Camera>: destructorul virtual"
         << " apeleaza si destructorul subclasei --" << endl;
}

// ---------------------------------------------------------------
// 3. Namespaces
// ---------------------------------------------------------------
void namespaces()
{
    titlu("3. Namespaces");

    cout << "  Clasele sunt grupate in namespace-uri:" << endl;
    cout << "    hotel::interfete   - IAfisabil" << endl;
    cout << "    hotel::camere      - Camera, CameraSingle, Apartament" << endl;
    cout << "    hotel::rezervari   - Rezervare, RezervareGrup" << endl;
    cout << "    hotel::facturare   - Factura" << endl << endl;

    cout << "  Nume complet, fara declaratia using:" << endl;
    hotel::camere::CameraSingle camera(501);
    cout << "    " << camera << endl;
}

int main()
{
    cout << endl << "Aplicatie Hotel - Item 13, Item 14 si temele de laborator" << endl;

    item13();
    item14();
    supraincarcareOperatori();
    mostenire();
    namespaces();

    cout << endl << "========== Sfarsit ==========" << endl;
    return 0;
}
