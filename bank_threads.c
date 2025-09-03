#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int account_balance = 1000;

void* balance_enquiry(void* arg) {
    printf("[Balance Enquiry] Current balance: Rs. %d\n", account_balance);
    return NULL;
}

void* cash_withdrawal(void* arg) {
    int amount = *(int*)arg;
    if (amount <= account_balance) {
        account_balance -= amount;
        printf("[Withdrawal] Rs. %d withdrawn. New balance: Rs. %d\n", amount, account_balance);
    } else {
        printf("[Withdrawal] Insufficient balance. Requested: Rs. %d, Available: Rs. %d\n", amount, account_balance);
    }
    return NULL;
}

void* deposit_amount(void* arg) {
    int amount = *(int*)arg;
    account_balance += amount;
    printf("[Deposit] Rs. %d deposited. New balance: Rs. %d\n", amount, account_balance);
    return NULL;
}

int main() {
    pthread_t t1, t2, t3;
    int withdrawal_amount = 300;
    int deposit_amount_val = 500;

    pthread_create(&t1, NULL, balance_enquiry, NULL);
    sleep(1);

    pthread_create(&t2, NULL, cash_withdrawal, &withdrawal_amount);
    sleep(1);

    pthread_create(&t3, NULL, deposit_amount, &deposit_amount_val);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    printf("[Main] Final balance: Rs. %d\n", account_balance);

    return 0;
}