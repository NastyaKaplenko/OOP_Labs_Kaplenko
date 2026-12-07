#include "lab2.h"

Insect::Insect() {
    strcpy_s(name, sizeof(name), "Безымянное");
    legs = 0;
    wings = false;
    strcpy_s(color, sizeof(color), "неизвестный");
}

Insect::Insect(const char* n, int l, bool w, const char* c) {
    strncpy_s(name, sizeof(name), n, 49);
    legs = l;
    wings = w;
    strncpy_s(color, sizeof(color), c, 29);
}

Insect::Insect(const Insect& other) {
    strcpy_s(name, sizeof(name), other.name);
    legs = other.legs;
    wings = other.wings;
    strcpy_s(color, sizeof(color), other.color);
}

Insect::~Insect() {} //деструктор

// Конструктор, используем после calloc
void Insect::Init(const char* n, int l, bool w, const char* c) {
    strncpy_s(name, sizeof(name), n, 49);
    legs = l;
    wings = w;
    strncpy_s(color, sizeof(color), c, 29);
}

void Insect::SetName(const char* n) {
    strncpy_s(name, sizeof(name), n, 49);
}

void Insect::SetColor(const char* c) {
    strncpy_s(color, sizeof(color), c, 29);
}

void Insect::Print() const {
    cout << "Насекомое: " << name
        << " | Кол-во ног: " << legs
        << " | Крылья: " << (wings ? "есть" : "нет")
        << " | Цвет: " << color
        << endl;
}
