# Hotel - Item 13, Item 14 (Effective C++) si teme de laborator

Aplicatie demonstrativa in C++ pentru:

- Item 13: Use objects to manage resources
- Item 14: Think carefully about copying behavior in resource-managing classes
- Supraincarcarea operatorilor (copy assignment, move assignment, +=, [], <<)
- Mostenire, functii virtuale, functii pur virtuale, interfete
- Namespaces

## Clase

| Clasa | Namespace | Rol |
|-------|-----------|-----|
| `IAfisabil` | `hotel::interfete` | interfata (doar functii pur virtuale) + `operator<<` |
| `Camera` | `hotel::camere` | clasa abstracta, implementeaza `IAfisabil` |
| `CameraSingle`, `Apartament` | `hotel::camere` | subclasele lui `Camera` |
| `creeazaCamera()` | `hotel::camere` | creeaza camere si returneaza `unique_ptr` (Item 13) |
| `Rezervare` | `hotel::rezervari` | RAII: ocupa camera in constructor, o elibereaza in destructor; copiere interzisa, mutare permisa (Item 13, 14) |
| `RezervareGrup` | `hotel::rezervari` | numararea referintelor cu `shared_ptr` si deleter propriu (Item 14) |
| `Factura` | `hotel::facturare` | copiere in adancime, toti operatorii (Item 14, operatori) |

## Structura

```
hotel/
├── CMakeLists.txt              # proiectul, standardul C++, add_subdirectory(src)
├── inc/
│   ├── interfete/afisabil.hpp
│   ├── camere/                 # camera, camera_single, apartament, fabrica_camere
│   ├── rezervari/              # rezervare, rezervare_grup
│   └── facturare/              # factura
└── src/
    ├── CMakeLists.txt          # cele 3 biblioteci + executabilul
    ├── main.cpp
    ├── camere/CMakeLists.txt     # biblioteca statica "camere"
    ├── rezervari/CMakeLists.txt  # biblioteca statica "rezervari" (foloseste "camere")
    └── facturare/CMakeLists.txt  # biblioteca statica "facturare"
```

## Rulare

```bash
mkdir build
cd build
cmake ..
make
./hotel
```
