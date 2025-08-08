//
// Created by Rahul  joshi on 05/08/25.
//
#pragma once
#include <mutex>

class BankAccount {
public :
    explicit BankAccount(double initialBalance = 0.0);

    // Delete copy operations
    BankAccount(const BankAccount&) = delete;
    BankAccount& operator=(const BankAccount&) = delete;

    // Move operations
    BankAccount(BankAccount&& other) noexcept;
    BankAccount& operator=(BankAccount&& other) noexcept;

    void deposit(double amount);
    bool withdraw(double amount);
    double getBalance() const ;

private:
    double balance_ ;
    //mutex
    std::mutex  mtx_ ;
};