/*
 * Name: (write your name here)
 * Date: (write the date you finished the program here)
 *
 * The hardest part of the homework:
 *   (write 1-2 sentences in your own words)
 *
 * The most important or useful part for my learning:
 *   (write 1-2 sentences in your own words)
 *
 * Other comments:
 *   (write 1-2 sentences in your own words)
 */

#include <stdio.h>
#include <string.h>

/* Constants: a name is easier to understand than a "magic number" */
#define TEXT_SIZE 100            /* size of the text variables (PIN, name, validity) */
#define ACCOUNT_NUMBER_SIZE 50   /* size of the account number text */
#define FILE_NAME_SIZE 100       /* size of a file name text */
#define ACTION_SIZE 20           /* size of "Balance", "Withdrawal", "Deposit", "End" */
#define DATE_SIZE 11             /* "yyyy/mm/dd" is 10 characters + '\0' */
#define TIME_SIZE 9              /* "hh:mm:ss" is 8 characters + '\0' */

#define MAX_PIN_ATTEMPTS 3

#define MIN_WITHDRAWAL 20        /* euros */
#define MAX_WITHDRAWAL 1000      /* euros */
#define MIN_BALANCE_LEFT 20      /* this much must stay on the account */

#define MIN_DEPOSIT 10.0         /* euros */
#define MAX_DEPOSIT 1000.0       /* euros */
#define MAX_BALANCE 2000.0       /* the account can never hold more than this */

/*
 * A struct groups related variables under one name.
 * Account holds everything we know about the client's account.
 */
typedef struct {
    char accountNumber[ACCOUNT_NUMBER_SIZE];
    char pinCode[TEXT_SIZE];
    char cardHolder[TEXT_SIZE];
    char validity[TEXT_SIZE];
    double balance;
} Account;

/* Function prototypes */
int readInteger(void);
double readDouble(void);
void clearBuffer(void);
void readCharacterString(char aString[], int stringSize);

void removeLineEnd(char text[]);
void getAccountFileName(Account *account, char fileName[]);
int readAccountFile(Account *account);
void askAccountNumber(Account *account);
int askPinCode(Account *account);

int main(void) {

    Account account;

    printf("*** Welcome to use the ATM! ***\n");

    /* Step 1: validate the client */
    askAccountNumber(&account);

    if (askPinCode(&account) == 0) {
        printf("\n***** Too many wrong attempts!\n");
        printf("\nYour account is closed\n");
        return 0;
    }

    /* The PIN was correct. The menu is added on day 2. */
    printf("\nLogin ok. Welcome, %s!\n", account.cardHolder);
    printf("\nThank you for using the ATM. Goodbye!\n");
    return 0;
}

/* ---------- Functions ---------- */

/* Removes the end-of-line characters ('\n' and the Windows '\r') from the end of a text */
void removeLineEnd(char text[]) {

    size_t length = strlen(text);   /* size_t = the type strlen gives: a whole number, never negative */

    while (length > 0 && (text[length - 1] == '\n' || text[length - 1] == '\r')) {
        length = length - 1;
        text[length] = '\0';
    }
}

/* Makes the text "nnnnn.dat" */
void getAccountFileName(Account *account, char fileName[]) {

    strcpy(fileName, account->accountNumber);
    strcat(fileName, ".dat");
}

/*
 * Reads the 4 lines of the account file: PIN, name, validity and balance.
 * Returns 1 if the file was read, 0 if the file does not exist (or is damaged).
 */
int readAccountFile(Account *account) {

    char fileName[FILE_NAME_SIZE];
    FILE *file;

    getAccountFileName(account, fileName);

    file = fopen(fileName, "r");
    if (file == NULL) {
        return 0;
    }

    if (fgets(account->pinCode, TEXT_SIZE, file) == NULL ||
        fgets(account->cardHolder, TEXT_SIZE, file) == NULL ||
        fgets(account->validity, TEXT_SIZE, file) == NULL ||
        fscanf(file, "%lf", &account->balance) != 1) {
        fclose(file);
        return 0;
    }

    fclose(file);

    removeLineEnd(account->pinCode);
    removeLineEnd(account->cardHolder);
    removeLineEnd(account->validity);

    return 1;
}

/* Asks for the account number until a matching account file is found */
void askAccountNumber(Account *account) {

    int accountFound = 0;

    while (accountFound == 0) {
        printf("\nGive account number: ");
        readCharacterString(account->accountNumber, ACCOUNT_NUMBER_SIZE);

        accountFound = readAccountFile(account);

        if (accountFound == 0) {
            printf("Wrong account number!\n");
        }
    }
}

/* Gives the client 3 tries. Returns 1 if the PIN was correct, 0 if not. */
int askPinCode(Account *account) {

    char enteredPin[TEXT_SIZE];
    int attempt;

    for (attempt = 1; attempt <= MAX_PIN_ATTEMPTS; attempt++) {
        printf("\nGive your account PIN code (%d. try): ", attempt);
        readCharacterString(enteredPin, TEXT_SIZE);

        if (strcmp(enteredPin, account->pinCode) == 0) {
            return 1;
        }

        printf("***** Wrong PIN code!\n");
    }

    return 0;
}

/* ---------- Given utility functions (unchanged) ---------- */

int readInteger(void) {

    int number;
    char character;
    int status;

    while ((status = scanf("%d%c", &number, &character)) == 0 || (2 == status && character != '\n')) {
        clearBuffer();
        printf("You did not enter an integer, try again > ");
    }

    return number;
}

double readDouble(void) {

    double number;
    char character;
    int status;

    while ((status = scanf("%lf%c", &number, &character)) == 0 || (2 == status && character != '\n')) {
        clearBuffer();
        printf("You did not enter a real number, try again > ");
    }

    return number;
}

void clearBuffer(void) {

    while (fgetc(stdin) != '\n');
}

void readCharacterString(char aString[], int stringSize) {

    fgets(aString, stringSize, stdin);

    if (aString[strlen(aString) - 1] == '\n')
        aString[strlen(aString) - 1] = '\0';
    else
        clearBuffer();
}
