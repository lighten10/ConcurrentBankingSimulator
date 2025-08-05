//
// Created by Rahul  joshi on 05/08/25.
//

#include "BankAccount.h"

BankAccount::BankAccount(double initialBalance): balance_(initialBalance) {}

void BankAccount::deposit(double amount) {
    balance_ += amount;
    return ;
}

bool BankAccount::withdraw(double amount) {
    if (balance_ > amount) {
        balance_ -= amount;
        return true;
    }
    return false ;
}

double BankAccount::getBalance() const {
    return balance_;
}


