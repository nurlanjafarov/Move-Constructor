#pragma once
#include <iostream>
using namespace std;

class Airplane {
    int _id;
    char* _model = nullptr;
    char* _color = nullptr;
    double _engine;
    int _capacity;
public:
    static int staticId;
    static int MAXCOUNT;

    Airplane(const char* model, const char* color, double engine, int capacity)
        : _engine(engine), _capacity(capacity)
    {
        this->_id = ++staticId;
        int m_say = 0;
        while (model[m_say] != '\0') m_say++;
        this->_model = new char[m_say + 1];
        for (int i = 0; i <= m_say; i++) this->_model[i] = model[i];

        int r_say = 0;
        while (color[r_say] != '\0') r_say++;
        this->_color = new char[r_say + 1];
        for (int i = 0; i <= r_say; i++) this->_color[i] = color[i];
    }
    Airplane(Airplane&& other) noexcept
        : _id(other._id), _model(other._model), _color(other._color),
        _engine(other._engine), _capacity(other._capacity)
    {
        other._model = nullptr;
        other._color = nullptr;
        other._id = 0;
    }
    int getId() { return this->_id; }
    int getCapacity() { return this->_capacity; }
    char* getColor() { return this->_color; }
    void print() {
        cout << "ID:" << this->_id << "Model: " << this->_model
            << " Color: " << this->_color << " Storage: " << this->_capacity << endl;
    }

    ~Airplane() {
        delete[] this->_model;
        delete[] this->_color;
    }
};

int Airplane::staticId = 0;
int Airplane::MAXCOUNT = 50;
