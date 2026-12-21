#include "account.h"
#include <cmath>
#include <iostream>
#include <stdexcept>

double SavingsAccount::total = 0;

SavingsAccount::SavingsAccount(int date, int id, double rate)
    : id(id), rate(rate), lastDate(date) {}

void SavingsAccount::record(int date, double amount) {
    if (date < lastDate) throw std::invalid_argument("date");
    accumulation = accumulate(date);
    lastDate = date;
    amount = std::round(amount * 100) / 100;
    balance += amount;
    total += amount;
}

void SavingsAccount::deposit(int date, double amount) {
    if (amount <= 0) throw std::invalid_argument("deposit");
    record(date, amount);
}

void SavingsAccount::withdraw(int date, double amount) {
    if (amount <= 0 || amount > balance) throw std::invalid_argument("withdraw");
    record(date, -amount);
}

void SavingsAccount::settle(int date) {
    double interest = accumulate(date) * rate / 365;
    record(date, interest);
    accumulation = 0;
}

void SavingsAccount::show() const {
    std::cout << '#' << getId() << " balance=" << getBalance() << '\n';
}
