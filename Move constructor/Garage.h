#pragma once
#include <cassert>
#include "Airplane.h"

class Garage {
    Airplane** airplanes = nullptr;
    size_t _count = 0;
    char* _name = nullptr;
    char* _address = nullptr;
public:
    explicit Garage(const char* name, const char* address) {
        assert(name != nullptr);
        assert(address != nullptr);

        int n_say = 0;
        while (name[n_say] != '\0') n_say++;
        this->_name = new char[n_say + 1];
        for (int i = 0; i <= n_say; i++) this->_name[i] = name[i];

        int a_say = 0;
        while (address[a_say] != '\0') a_say++;
        this->_address = new char[a_say + 1];
        for (int i = 0; i <= a_say; i++) this->_address[i] = address[i];
    }

    void addAirplane(Airplane* plane) {
        assert(plane != nullptr);
        assert(this->_count < Airplane::MAXCOUNT && "Max limit reached!");

        Airplane** yeniMassiv = new Airplane * [this->_count + 1];
        for (size_t i = 0; i < this->_count; i++) {
            yeniMassiv[i] = this->airplanes[i];
        }
        yeniMassiv[this->_count] = plane;

        delete[] this->airplanes;
        this->airplanes = yeniMassiv;
        this->_count++;
    }

    Airplane* getAirplaneById(int id) {
        for (size_t i = 0; i < this->_count; i++) {
            if (this->airplanes[i]->getId() == id) return this->airplanes[i];
        }
        return nullptr;
    }

    Airplane** getAirplanesCapacityGreaterThan(int capacity) {
        int tapilanSayi = 0;
        for (size_t i = 0; i < this->_count; i++) {
            if (this->airplanes[i]->getCapacity() > capacity) tapilanSayi++;
        }
        if (tapilanSayi == 0) return nullptr;

        Airplane** tapilanlar = new Airplane * [tapilanSayi + 1];
        int j = 0;
        for (size_t i = 0; i < this->_count; i++) {
            if (this->airplanes[i]->getCapacity() > capacity) {
                tapilanlar[j++] = this->airplanes[i];
            }
        }
        tapilanlar[tapilanSayi] = nullptr;
        return tapilanlar;
    }

    Airplane** getAirplanesByColor(const char* color) {
        int tapilanSayi = 0;
        for (size_t i = 0; i < this->_count; i++) {
            bool eynidir = true;
            int k = 0;
            char* aColor = this->airplanes[i]->getColor();
            while (color[k] != '\0' || aColor[k] != '\0') {
                if (color[k] != aColor[k]) { eynidir = false; break; }
                k++;
            }
            if (eynidir) tapilanSayi++;
        }
        if (tapilanSayi == 0) return nullptr;

        Airplane** tapilanlar = new Airplane * [tapilanSayi + 1];
        int idx = 0;
        for (size_t i = 0; i < this->_count; i++) {
            bool eynidir = true;
            int k = 0;
            char* aColor = this->airplanes[i]->getColor();
            while (color[k] != '\0' || aColor[k] != '\0') {
                if (color[k] != aColor[k]) { eynidir = false; break; }
                k++;
            }
            if (eynidir) tapilanlar[idx++] = this->airplanes[i];
        }
        tapilanlar[tapilanSayi] = nullptr;
        return tapilanlar;
    }

    void print() {
        cout << "\n Garage: " << this->_name << " (" << this->_address << ")\n";
        for (size_t i = 0; i < this->_count; i++) {
            this->airplanes[i]->print();
        }
    }
    ~Garage() {
        delete[] this->_name;
        delete[] this->_address;
        delete[] this->airplanes;
    }
};
