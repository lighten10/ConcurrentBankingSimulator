cmake_minimum_required(VERSION 3.31)
project(ConcurrentBankingTransaction)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address -g")
set(CMAKE_LINKER_FLAGS "${CMAKE_LINKER_FLAGS} -fsanitize=address")


add_executable(ConcurrentBankingTransaction
               main.cpp
               src/BankAccount.cpp
)
