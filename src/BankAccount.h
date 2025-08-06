//
// Created by Rahul  joshi on 05/08/25.
//
#pragma once
#include <mutex>

class BankAccount {
public :
    BankAccount(double initialBalance = 0.0);
    void deposit(double amount);
    bool withdraw(double amount);
    double getBalance() const ;

private:
    double balance_ ;
    //mutex
    std::mutex  mtx_ ;
};