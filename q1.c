#include <stdio.h>

int repayment(int loan, int interestRate, int years, int installment)
{
    if (loan <= 0 || years == 0)
    {
        return 0;
    }

    int interest = loan * interestRate / 100;
    loan = loan + interest;

    int payment = (loan < installment) ? loan : installment;

    loan = loan - payment;

    printf("Year %d: Remaining loan = %d\n", years, loan);

    return payment + repayment(loan, interestRate, years - 1, installment);
}

int Instllments()
{
    int monthlyInstallment;
    printf("What is your yearly installment? ");
    scanf("%d", &monthlyInstallment);
    return monthlyInstallment;
}

int main()
{
    int loan = 100000;
    int interestRate = 5;
    int years = 3;

    int installment = Instllments();

    int totalPaid = repayment(loan, interestRate, years, installment);

    printf("\nTotal paid = %d\n", totalPaid);

    return 0;
}
