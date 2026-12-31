
// SACCO Loan Guarantor Assessment System (Case 24, Version F)
// Group EG01
#include <stdio.h>
#include <time.h>

// Shown when the program starts
#define BUSINESS_NAME "EG01 SACCO"
#define GROUP_NUMBER  "EG01"

// Loan limits and band ceilings (UGX)
const int MIN_LOAN  = 50000;
const int BAND1_MAX = 1000000;
const int BAND2_MAX = 5000000;
const int BAND3_MAX = 20000000;
const int MAX_LOAN  = 50000000;

// Guarantors required in each band
const int BAND1_G = 1;
const int BAND2_G = 2;
const int BAND3_G = 3;
const int BAND4_G = 4;

// Limits on guarantors offered
const int MIN_OFFERED = 0;
const int MAX_OFFERED = 10;

int main(void) {
    int amount, offered, required, band, shortfall, max_supported;
    char next;
    char reference[40];
    time_t now;

    printf("SACCO Loan Guarantor Assessment System\n");
    printf("Client:   %s\n", BUSINESS_NAME);
    printf("Group:    %s\n\n", GROUP_NUMBER);

    // next must be the Enter key, so inputs like 2.5 or 12abc are refused.
    // %9d reads at most 9 digits, so a very long number cannot overflow.
    printf("Enter loan amount (UGX): ");
    if (scanf("%9d%c", &amount, &next) != 2 || next != '\n'
        || amount < MIN_LOAN || amount > MAX_LOAN) {
        printf("Rejected: Loan amount must be a whole number from %d to %d UGX.\n",
               MIN_LOAN, MAX_LOAN);
        return 0;
    }

    printf("Enter number of guarantors offered: ");
    if (scanf("%9d%c", &offered, &next) != 2 || next != '\n'
        || offered < MIN_OFFERED || offered > MAX_OFFERED) {
        printf("Rejected: Number of guarantors offered must be a whole number from %d to %d.\n",
               MIN_OFFERED, MAX_OFFERED);
        return 0;
    }

    // Find the required guarantors from the loan band
    if (amount <= BAND1_MAX) {
        band = 1;
        required = BAND1_G;
    } else if (amount <= BAND2_MAX) {
        band = 2;
        required = BAND2_G;
    } else if (amount <= BAND3_MAX) {
        band = 3;
        required = BAND3_G;
    } else {
        band = 4;
        required = BAND4_G;
    }

    // Extension 1: reference number made from the date and time
    now = time(NULL);
    strftime(reference, sizeof(reference), GROUP_NUMBER "-%Y%m%d-%H%M%S",
             localtime(&now));

    // Extension 2: how many more guarantors are needed (0 if accepted)
    shortfall = offered >= required ? 0 : required - offered;

    // Extension 3: largest loan the offered guarantors can support
    if (offered >= BAND4_G)
        max_supported = MAX_LOAN;
    else if (offered >= BAND3_G)
        max_supported = BAND3_MAX;
    else if (offered >= BAND2_G)
        max_supported = BAND2_MAX;
    else if (offered >= BAND1_G)
        max_supported = BAND1_MAX;
    else
        max_supported = 0;

    printf("\n========== SACCO LOAN ASSESSMENT SLIP ==========\n");
    printf("Reference number:     %s\n", reference);
    printf("Loan amount (UGX):    %d\n", amount);
    printf("Loan band:            %d\n", band);
    printf("Guarantors offered:   %d\n", offered);
    printf("Guarantors required:  %d\n", required);
    printf("Decision:             %s\n",
           shortfall == 0 ? "ACCEPTED" : "REJECTED (too few guarantors)");
    printf("Guarantors to add:    %d\n", shortfall);
    printf("Max loan (UGX):       %d\n", max_supported);
    printf("================================================\n");
    return 0;
}
