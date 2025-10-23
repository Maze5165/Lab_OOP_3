#include <iostream>
#include <string>
using namespace std;

class Longlong {
    long h; unsigned long l;
public:
    // Конструктори
    Longlong() : h(0), l(0) {}  // Конструктор за замовчуванням
    Longlong(long high, unsigned long low) : h(high), l(low) {}  // Конструктор з параметрами
    Longlong(const Longlong& other) : h(other.h), l(other.l) {}  // Конструктор копіювання

    void Init(long high = 0, unsigned long low = 0) { h = high; l = low; }
    void Read() { cout << "h, l: "; cin >> h >> l; }
    void Display() const { cout << "(" << h << ", " << l << ")\n"; }
    string toString() const { return "(" + to_string(h) + ", " + to_string(l) + ")"; }

    Longlong add(const Longlong& o) const {
        Longlong r; r.l = l + o.l;
        r.h = h + o.h + (r.l < l ? 1 : 0);
        return r;
    }

    Longlong sub(const Longlong& o) const {
        Longlong r;
        if (l >= o.l) { 
            r.l = l - o.l; 
            r.h = h - o.h; 
        }
        else { 
            r.l = l - o.l; 
            r.h = h - o.h - 1;
        }
        return r;
    }

    Longlong mul(const Longlong& o) const {
        Longlong r; r.Init(0,0);
        unsigned long long t = (unsigned long long)l * o.l;
        r.l = t; 
        r.h = t >> 32; 
        t = (long long)h * o.l + (long long)o.h * l;
        r.h += t;
        return r;
    }

    Longlong div(const Longlong& o) const {
        if (o.h == 0 && o.l == 0) { cout << "Ділення на 0!\n"; return Longlong(); }
        Longlong r;
        if (o.h == 0) { r.h = h / o.l; r.l = l / o.l; }
        else r.Init(0, l / o.l);
        return r;
    }

    bool equ(const Longlong& o) const { return h == o.h && l == o.l; }
    bool greater(const Longlong& o) const { return h > o.h || (h == o.h && l > o.l); }
    bool less(const Longlong& o) const { return h < o.h || (h == o.h && l < o.l); }
};

int main() {
    Longlong a, b;
    
    cout << "Введіть значення a:\n";
    a.Read();
    cout << "Введіть значення b:\n";
    b.Read();
    
    cout << "\nРезультати:\n";
    cout << "a = "; a.Display();
    cout << "b = "; b.Display();
    
    cout << "a + b = "; a.add(b).Display();
    cout << "a - b = "; a.sub(b).Display();
    cout << "a * b = "; a.mul(b).Display();
    cout << "a / b = "; a.div(b).Display();
    
    cout << "a == b: " << (a.equ(b) ? "так" : "ні") << endl;
    cout << "a > b: " << (a.greater(b) ? "так" : "ні") << endl;
    cout << "a < b: " << (a.less(b) ? "так" : "ні") << endl;
    
    return 0;
}