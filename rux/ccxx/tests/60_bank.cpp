#include <cstdio>
#include <cstring>
class Account {
public:
    static int count;
    Account(const char *n, double b = 0) : balance(b) { strncpy(name, n, sizeof(name) - 1); name[sizeof(name)-1] = 0; count++; }
    virtual ~Account() { count--; }
    void deposit(double a) { balance += a; }
    virtual bool withdraw(double a) { if (a > balance) return false; balance -= a; return true; }
    double get() const { return balance; }
    const char *who() const { return name; }
    virtual const char *kind() const = 0;
protected:
    double balance;
    char name[16];
};
int Account::count = 0;
class Savings : public Account {
public:
    using Account::Account;
    const char *kind() const override { return "savings"; }
};
class Checking : public Account {
    double overdraft;
public:
    Checking(const char *n, double b, double od) : Account(n, b), overdraft(od) {}
    bool withdraw(double a) override { if (a > balance + overdraft) return false; balance -= a; return true; }
    const char *kind() const override { return "checking"; }
};
class Bank {
    Account *acc[8] = {};
    int n = 0;
public:
    ~Bank() { for (int i = 0; i < n; ++i) delete acc[i]; }
    template <class T, class... A> T *open(A&&... a) { T *p = new T(a...); acc[n++] = p; return p; }
    void report() const { for (int i = 0; i < n; i++) printf("%s %s %.2f\n", acc[i]->who(), acc[i]->kind(), acc[i]->get()); }
    Account *find(const char *name) { for (auto a : acc) if (a && strcmp(a->who(), name) == 0) return a; return nullptr; }
};
int main() {
    {
        Bank bank;
        auto s = bank.open<Savings>("ann", 100.0);
        bank.open<Checking>("bob", 50.0, 20.0);
        s->deposit(25);
        bool ok1 = bank.find("bob")->withdraw(60);
        bool ok2 = bank.find("ann")->withdraw(1000);
        printf("%d %d %d\n", ok1, ok2, Account::count);
        bank.report();
    }
    printf("%d\n", Account::count);
}
template <class R, class T> R conv(T x) { return static_cast<R>(x + 1); }
struct Base {
    int x, y;
    Base(int a, int b) : x(a), y(b) {}
};
struct Derived : public Base {
    using Base::Base;
    int z = 9;
};
struct Maker {
    int n = 0;
    template <class T, class... A> T *open(A &&...a) {
        T *p = new T(a...);
        n++;
        return p;
    }
};
struct Tail {
    Tail() {
        Maker m;
        auto d = m.open<Derived>(1, 2);
        printf("%.1f %d %.1f ", conv<double>(2), conv<int>(3.7), conv<double>(4));
        printf("%d%d%d %d\n", d->x, d->y, d->z, m.n);
        delete d;
    }
} tail_check;
