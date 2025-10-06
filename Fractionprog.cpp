#include <Windows.h>
#include <iostream>
using namespace std;

class Fraction {
private:
    int Num;
    int Den;

    int Gcd(int a, int b) const 
    {
        a = (a < 0) ? -a : a;
        b = (b < 0) ? -b : b;
        while (b != 0) {
            int temp = a % b;
            a = b;
            b = temp;
        }
        return (a == 0) ? 1 : a;
    }



    void Simplify()
    {
        int g = Gcd(Num, Den);
        Num /= g;
        Den /= g;
        if (Den < 0) {
            Num = -Num;
            Den = -Den;
        }
    }



public:
    Fraction(int n = 0, int d = 1)
    {
        if (d == 0)
        {
            cout << "Помилка: знаменник не може бути нулем!\n";
            Den = 1;
        }
        else 
        {
            Den = d;
        }
        Num = n;
        Simplify();
    }



    friend ostream& operator<<(ostream& out, const Fraction& f) 
    {
        out << f.Num << "/" << f.Den;
        return out;
    }



    friend istream& operator>>(istream& in, Fraction& f)
    {
        char slash;
        in >> f.Num >> slash >> f.Den;
        if (f.Den == 0)
        {
            cout << "Помилка: знаменник не може бути нулем!\n";
            f.Den = 1;
        }
        f.Simplify();
        return in;
    }


    Fraction operator+(const Fraction& other) const
    {
        return Fraction(Num * other.Den + other.Num * Den, Den * other.Den);
    }


    Fraction operator-(const Fraction& other) const 
    {
        return Fraction(Num * other.Den - other.Num * Den, Den * other.Den);
    }


    Fraction operator*(const Fraction& other) const
    {
        return Fraction(Num * other.Num, Den * other.Den);
    }


    Fraction operator/(const Fraction& other) const
    {
        if (other.Num == 0) 
        {
            cout << "Помилка: ділення на нуль!\n";
            return Fraction(0, 1);
        }
        return Fraction(Num * other.Den, Den * other.Num);
    }
};



int main()
{

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);


    Fraction a, b;
    cout << "Введіть перший дріб (наприклад 1/2): ";
    cin >> a;
    cout << "Введіть другий дріб (наприклад 3/4): ";
    cin >> b;

    cout << "\nСума: " << a + b;
    cout << "\nРізниця: " << a - b;
    cout << "\nДобуток: " << a * b;
    cout << "\nДілення: " << a / b << endl;
}