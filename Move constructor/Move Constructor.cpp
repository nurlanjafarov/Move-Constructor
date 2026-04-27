#include "Airplane.h"
#include "Garage.h"

int main() {
    Airplane* a1 = new Airplane("Antonov A-10", "White", 3.0, 269);
    Airplane* a2 = new Airplane("Lockheed C-5 Galaxy", "Gray (Specific Color) ", 5.5, 500); //radar cekmir

    Garage g("Garage 64", "Zangilan (Azerbaijan)");
    g.addAirplane(a1);
    g.addAirplane(a2);

    g.print();

    delete a1;
    delete a2;

    return 0;
}
