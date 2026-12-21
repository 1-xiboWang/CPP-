#ifndef ACCOUNT_H
#define ACCOUNT_H

class SavingsAccount {
    int id;
    double balance = 0;
    double rate;
    int lastDate;
    double accumulation = 0;
    static double total;

    double accumulate(int date) const {
        return accumulation + balance * (date - lastDate);
    }
    void record(int date, double amount);

public:
    SavingsAccount(int date, int id, double rate);
    int getId() const { return id; }
    double getBalance() const { return balance; }
    static double getTotal() { return total; }
    void deposit(int date, double amount);
    void withdraw(int date, double amount);
    void settle(int date);
    void show() const;
};

#endif
