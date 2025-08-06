#include <iostream>
#include "src/BankAccount.h"
#include "src/ThreadSafeQueue.h"
#include<memory>
#include <thread>

#include "src/Transcation.h"

// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
int main() {
    ThreadSafeQueue<Transaction> queue;

    std::thread worker([&]() {
        Transaction txn = queue.waitPop();
        std::cout<<"Worker got txn : account "<<txn.accountId<<" ,amount "<<txn.amount<<"\n ";

        bool success = (txn.type == TransactionType::Deposit ) || (txn.amount <= 50.00);

        txn.resultPromise.set_value(success);
    });


    std::thread producer([&]() {
        Transaction txn ;
        txn.accountId = 10;
        txn.amount = 1000.00;
        txn.type = TransactionType::Deposit;

        auto future = txn.resultPromise.get_future(); // what is this ;
        queue.push(std::move(txn));

        bool ok = future.get() ;
        std::cout<<" producer : withdrawl of 1000 "<< (ok ? "succeed" : "failed") << "\n";
    });

    producer.join();
    worker.join();

    return 0;
}