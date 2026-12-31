#include <stdio.h>

#define MIN_LOAN 50000
#define MAX_LOAN 50000000
#define BAND1_MAX 1000000
#define BAND2_MAX 5000000
#define BAND3_MAX 20000000
#define MIN_GUARANTORS 0
#define MAX_GUARANTORS 10

int main(void)
{
    int loan, offered, required;
    char next;

    printf("Loan amount (UGX): ");
    if (scanf("%d%c", &loan, &next) != 2 || next != '\n'
        || loan < MIN_LOAN || loan > MAX_LOAN) {
        printf("Invalid loan amount: enter a whole number "
               "from %d to %d.\n", MIN_LOAN, MAX_LOAN);
        return 1;
    }

    printf("Guarantors offered: ");
    if (scanf("%d%c", &offered, &next) != 2 || next != '\n'
        || offered < MIN_GUARANTORS || offered > MAX_GUARANTORS) {
        printf("Invalid number of guarantors: enter a whole "
               "number from %d to %d.\n",
               MIN_GUARANTORS, MAX_GUARANTORS);
        return 1;
    }

    if (loan <= BAND1_MAX)
        required = 1;
    else if (loan <= BAND2_MAX)
        required = 2;
    else if (loan <= BAND3_MAX)
        required = 3;
    else
        required = 4;

    printf("\n--- LOAN ASSESSMENT SLIP ---\n");
    printf("Loan amount:         UGX %d\n", loan);
    printf("Guarantors offered:  %d\n", offered);
    printf("Guarantors required: %d\n", required);
    printf("Decision:            %s\n",
           offered >= required ? "ACCEPTED" : "REJECTED");
    return 0;
}
