cmake_minimum_required(VERSION 3.31)
project(ConcurrentBankingTransaction)

set(CMAKE_CXX_STANDARD 20)

add_executable(ConcurrentBankingTransaction
               main.cpp
               src/BankAccount.cpp
)
