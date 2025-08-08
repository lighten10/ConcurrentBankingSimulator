//
// Created by Rahul  joshi on 05/08/25.
//

#include "BankAccount.h"


BankAccount::BankAccount(double initialBalance): balance_(initialBalance) {}

BankAccount::BankAccount(BankAccount&& other) noexcept {
    std::lock_guard<std::mutex> lock(other.mtx_);
    balance_ = other.balance_;
    other.balance_ = 0.0;
}


void BankAccount::deposit(double amount) {
    {
        std::lock_guard<std::mutex> lock(mtx_);
        balance_ += amount;
    }
}

bool BankAccount::withdraw(double amount) {
    {
        std::lock_guard<std::mutex> lock(mtx_);
        if (balance_ > amount) {
            balance_ -= amount;
            return true;
        }
        return false ;
    }
}

double BankAccount::getBalance() const {

        return balance_;

}


