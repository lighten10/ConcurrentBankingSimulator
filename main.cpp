#include <iostream>
#include "src/BankAccount.h"
#include "src/ThreadSafeQueue.h"
#include<memory>
#include <thread>
#include<vector>
#include<future>
#include<utility>
#include "src/Transcation.h"
#include <cstdlib>

// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
int main() {
    int num_of_accounts = 5;
    int num_of_producers  =2 ;
    int num_of_workers  = 2 ;

    std::vector<BankAccount> accounts;
    accounts.reserve(num_of_accounts);
    for (int i=0;i<num_of_accounts;i++) {
        accounts.push_back(BankAccount(100.0));
    }

    //initiate ThreadSafeQueue
    ThreadSafeQueue<Transaction> queue_;

    std::vector<std::thread> producers;
    std::vector<std::thread> workers;

    //producers
    for(int p=0;p<num_of_producers;p++) {
        producers.emplace_back([& , p]() {
            for(int i=0;i<10;i++)
                {
                    Transaction txn;
                    txn.accountId = rand() % num_of_accounts ;
                    txn.type = rand() % 2 ? TransactionType::Deposit : TransactionType::Withdraw ;
                    txn.amount = (txn.type == TransactionType::Deposit) ? 20.0 : 50.0;

                    auto fut = txn.resultPromise.get_future();
                    queue_.push(std::move(txn));
                    auto success = fut.get();
                    std::cout<<"producer "<<p <<" , txn "<<i<<" is "<<(success ? "Ok\n" : "FAIL \n");
            };
        });
    }

    //workers
    for(int w =0;w<num_of_workers;w++) {
        workers.emplace_back([& ,w ]()
        {
            while (true) {
                std::cout << "[Worker] about to waitPop()\n";
                auto txn = queue_.waitPop();
                if (txn.accountId < 0) {
                    std::cout << "[Worker] sentinel, exiting\n";
                    break;
                }

                if (txn.accountId < 0 || txn.accountId >= accounts.size()) {
                    std::cerr << "ERROR: invalid accountId=" << txn.accountId << "\n";
                    continue;
  }


                std::cout << "[Worker] processing account " << txn.accountId << "\n";
                bool ok =false ;
                if (txn.type == TransactionType::Deposit) {
                   accounts[txn.accountId].deposit(txn.amount);
                    ok = true;
                }else {
                    ok = accounts[txn.accountId].withdraw(txn.amount);
                }
                txn.resultPromise.set_value(ok);
            }

        });
    }

    //join producers
    for (auto &p : producers) {
        p.join();
    }

    for(int w = 0;w <num_of_workers ; w++) {
        Transaction stop ;
        stop.accountId = -1;
        stop.type = TransactionType::Deposit;
        stop.amount = 0;
        queue_.push(std::move(stop));
    }

    //join workers
    for (auto& w : workers) {
        w.join();
    }


    std::cout<<"Final Balanaces of account : \n";
    for (int i=0;i<num_of_accounts;i++) {
        std::cout<<"account "<<i<<" has balance : " <<accounts[i].getBalance()<<" \n";
    }

}