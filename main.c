
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_CARDS 100
#define MAX_TRANSACTIONS 1000
#define MAX_BALANCE 100000
#define MAX_RIDES 20
#define FARE_FIRST 1000
#define FARE_NEXT 500

#define CARD_FILE "bd2/data/cards.txt"
#define TRANSACTION_FILE "bd2/data/transactions.txt"

typedef struct {
    int cardNumber;
    char ownerName[50];
    double balance;
    int isActive;
} Card;

typedef struct {
    int cardNumber;
    char type[20];
    double amount;
} Transaction;

Card cards[MAX_CARDS];
Transaction transactions[MAX_TRANSACTIONS];

int cardCount = 0;
int transactionCount = 0;

/* Function prototypes */
int readInt(const char *message);
double readDouble(const char *message);
void readString(const char *message, char *str, int size);

void loadCards(void);
void saveCards(void);
void loadTransactions(void);
void saveTransactions(void);

void registerCard(void);
void displayCards(void);
int findCard(const char *key);
void searchCard(void);
void rechargeCard(Card *card);
void payFare(void);
int dailyCost(int rides);
void sortCards(void);
double calculateTotalRecursive(int index);
void showTransactions(void);
void addTransaction(int cardNumber, const char *type, double amount);
void deactivateCard(void);
void showMenu(void);

/* Safe input functions */
void readString(const char *message, char *str, int size) {
    printf("%s", message);

    if (fgets(str, size, stdin) == NULL) {
        str[0] = '\0';
        return;
    }

    str[strcspn(str, "\n")] = '\0';
}

int readInt(const char *message) {
    char input[100];
    char *end;
    long value;

    while (1) {
        readString(message, input, sizeof(input));

        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (end != input && *end == '\0' &&
            value >= INT_MIN && value <= INT_MAX) {
            return (int)value;
        }

        printf("Buruu orolt! Buhэл too oruulna uu.\n");
    }
}

double readDouble(const char *message) {
    char input[100];
    char *end;
    double value;

    while (1) {
        readString(message, input, sizeof(input));

        value = strtod(input, &end);

        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (end != input && *end == '\0' &&
            value > 0 && value <= MAX_BALANCE) {
            return value;
        }

        printf("Buruu dun! 0-%d hoorond eyreg too oruul.\n",
               MAX_BALANCE);
    }
}

/* File operations */
void loadCards(void) {
    FILE *file = fopen(CARD_FILE, "r");
    if (file == NULL) return;

    while (cardCount < MAX_CARDS &&
           fscanf(file, "%d|%49[^|]|%lf|%d\n",
                  &cards[cardCount].cardNumber,
                  cards[cardCount].ownerName,
                  &cards[cardCount].balance,
                  &cards[cardCount].isActive) == 4) {
        cardCount++;
    }

    fclose(file);
}

void saveCards(void) {
    FILE *file = fopen(CARD_FILE, "w");

    if (file == NULL) {
        printf("Cards file neeh bolomjgui!\n");
        return;
    }

    for (int i = 0; i < cardCount; i++) {
        fprintf(file, "%d|%s|%.2f|%d\n",
                cards[i].cardNumber,
                cards[i].ownerName,
                cards[i].balance,
                cards[i].isActive);
    }

    fclose(file);
}

void loadTransactions(void) {
    FILE *file = fopen(TRANSACTION_FILE, "r");
    if (file == NULL) return;

    while (transactionCount < MAX_TRANSACTIONS &&
           fscanf(file, "%d|%19[^|]|%lf\n",
                  &transactions[transactionCount].cardNumber,
                  transactions[transactionCount].type,
                  &transactions[transactionCount].amount) == 3) {
        transactionCount++;
    }

    fclose(file);
}

void saveTransactions(void) {
    FILE *file = fopen(TRANSACTION_FILE, "w");

    if (file == NULL) {
        printf("Transactions file neeh bolomjgui!\n");
        return;
    }

    for (int i = 0; i < transactionCount; i++) {
        fprintf(file, "%d|%s|%.2f\n",
                transactions[i].cardNumber,
                transactions[i].type,
                transactions[i].amount);
    }

    fclose(file);
}

/* Register a new card */
void registerCard(void) {
    if (cardCount >= MAX_CARDS) {
        printf("Kartiin too duursen!\n");
        return;
    }

    int number = readInt("Kartiin dugaar: ");

    for (int i = 0; i < cardCount; i++) {
        if (cards[i].cardNumber == number) {
            printf("Ene kartiin dugaar burtgeltei baina!\n");
            return;
        }
    }

    if (number <= 0) {
        printf("Kartiin dugaar eyreg baih yostoi!\n");
        return;
    }

    cards[cardCount].cardNumber = number;

    readString("Ezэмshigchiin ner: ",
               cards[cardCount].ownerName,
               sizeof(cards[cardCount].ownerName));

    if (strlen(cards[cardCount].ownerName) == 0 ||
        strchr(cards[cardCount].ownerName, '|') != NULL) {
        printf("Ner buruu baina!\n");
        return;
    }

    cards[cardCount].balance = 0;
    cards[cardCount].isActive = 1;

    cardCount++;
    saveCards();

    printf("Kart amjilttai burtgegdlee!\n");
}

/* Display all cards */
void displayCards(void) {
    if (cardCount == 0) {
        printf("Burtgeltei kart alga.\n");
        return;
    }

    printf("\n%-12s %-25s %-15s %-12s\n",
           "Kart", "Ezэмshigch", "Uldegdel", "Tuluv");

    for (int i = 0; i < cardCount; i++) {
        printf("%-12d %-25s %-15.2f %-12s\n",
               cards[i].cardNumber,
               cards[i].ownerName,
               cards[i].balance,
               cards[i].isActive ? "Active" : "Inactive");
    }
}

/* Search by card number or owner name */
int findCard(const char *key) {
    char number[20];

    for (int i = 0; i < cardCount; i++) {
        sprintf(number, "%d", cards[i].cardNumber);

        if (strcmp(number, key) == 0 ||
            strcmp(cards[i].ownerName, key) == 0) {
            return i;
        }
    }

    return -1;
}

void searchCard(void) {
    char key[50];

    readString("Kartiin dugaar esvel ezэмshigchiin ner: ",
               key, sizeof(key));

    int index = findCard(key);

    if (index == -1) {
        printf("Kart oldsongui!\n");
        return;
    }

    printf("\nKartiin dugaar: %d\n", cards[index].cardNumber);
    printf("Ezэмshigch: %s\n", cards[index].ownerName);
    printf("Uldegdel: %.2f tugrug\n", cards[index].balance);
    printf("Tuluv: %s\n",
           cards[index].isActive ? "Active" : "Inactive");
}

/* Recharge using pointer */
void rechargeCard(Card *card) {
    if (!card->isActive) {
        printf("Kart idevhgui baina!\n");
        return;
    }

    double amount = readDouble("Tsenegleh dun: ");

    if (card->balance + amount > MAX_BALANCE) {
        printf("Uldegdel %d tugruguus ih baij bolohgui!\n",
               MAX_BALANCE);
        return;
    }

    card->balance += amount;
    addTransaction(card->cardNumber, "Recharge", amount);

    saveCards();
    saveTransactions();

    printf("Amjilttai tseneglelee! Shine uldegdel: %.2f\n",
           card->balance);
}

/* Calculate fare from BD1 */
int dailyCost(int rides) {
    if (rides == 0) return 0;

    return FARE_FIRST + (rides - 1) * FARE_NEXT;
}

/* Pay bus fare */
void payFare(void) {
    int number = readInt("Kartiin dugaar: ");
    char key[20];

    sprintf(key, "%d", number);

    int index = findCard(key);

    if (index == -1) {
        printf("Kart oldsongui!\n");
        return;
    }

    if (!cards[index].isActive) {
        printf("Kart idevhgui baina!\n");
        return;
    }

    int rides;

    do {
        rides = readInt("Suultiin too (0-20): ");

        if (rides < 0 || rides > MAX_RIDES) {
            printf("0-20 hoorond oruulna uu!\n");
        }
    } while (rides < 0 || rides > MAX_RIDES);

    int cost = dailyCost(rides);

    if (rides == 0) {
        printf("Suult hiigeegui.\n");
        return;
    }

    if (cards[index].balance < cost) {
        printf("Uldegdel hureltsehgui! Heregtei: %d\n", cost);
        return;
    }

    cards[index].balance -= cost;
    addTransaction(number, "Payment", cost);

    saveCards();
    saveTransactions();

    printf("Tulbur amjilttai tulugdsun!\n");
    printf("Zardal: %d tugrug\n", cost);
    printf("Uldegdel: %.2f tugrug\n", cards[index].balance);
}

/* Sort cards by balance (descending) */
void sortCards(void) {
    for (int i = 0; i < cardCount - 1; i++) {
        for (int j = 0; j < cardCount - i - 1; j++) {
            if (cards[j].balance < cards[j + 1].balance) {
                Card temp = cards[j];
                cards[j] = cards[j + 1];
                cards[j + 1] = temp;
            }
        }
    }

    saveCards();
    printf("Kartuud uldegdleer ihээс baga ruu erэмbelegдlee.\n");
    displayCards();
}

/* Recursive total balance calculation */
double calculateTotalRecursive(int index) {
    if (index >= cardCount) {
        return 0;
    }

    return cards[index].balance +
           calculateTotalRecursive(index + 1);
}

/* Transaction management */
void addTransaction(int cardNumber, const char *type,
                    double amount) {
    if (transactionCount >= MAX_TRANSACTIONS) {
        printf("Guilgeenii san duursen!\n");
        return;
    }

    transactions[transactionCount].cardNumber = cardNumber;

    strcpy(transactions[transactionCount].type, type);

    transactions[transactionCount].amount = amount;

    transactionCount++;
}

void showTransactions(void) {
    if (transactionCount == 0) {
        printf("Guilgee alga.\n");
        return;
    }

    printf("\n%-12s %-20s %-15s\n",
           "Kart", "Turul", "Dun");

    for (int i = 0; i < transactionCount; i++) {
        printf("%-12d %-20s %-15.2f\n",
               transactions[i].cardNumber,
               transactions[i].type,
               transactions[i].amount);
    }
}

/* Deactivate a card */
void deactivateCard(void) {
    int number = readInt("Kartiin dugaar: ");
    char key[20];

    sprintf(key, "%d", number);

    int index = findCard(key);

    if (index == -1) {
        printf("Kart oldsongui!\n");
        return;
    }

    cards[index].isActive = 0;

    saveCards();

    printf("Kart idevhgui bolloo.\n");
}

/* Main menu */
void showMenu(void) {
    printf("\n====================================\n");
    printf("      BUS CARD MANAGEMENT SYSTEM\n");
    printf("====================================\n");
    printf("1. Shine kart burtgeh\n");
    printf("2. Buh kart harah\n");
    printf("3. Kart haih\n");
    printf("4. Kart tsenegleh\n");
    printf("5. Autobusnii tulbur tuluh\n");
    printf("6. Uldegdleer erэмbeleh\n");
    printf("7. Niit uldegdel tootsooloh\n");
    printf("8. Guilgeenii tuuh\n");
    printf("9. Kart idevhgui bolgoh\n");
    printf("0. Hadgalaad garah\n");
    printf("====================================\n");
}

/* Main function: fewer than 40 lines */
int main(void) {
    int choice;

    loadCards();
    loadTransactions();

    printf("Bus Card System amjilttai aslaa!\n");

    do {
        showMenu();
        choice = readInt("Songoltoo oruul: ");

        switch (choice) {
            case 1: registerCard(); break;
            case 2: displayCards(); break;
            case 3: searchCard(); break;
            case 4: {
                int number = readInt("Kartiin dugaar: ");
                char key[20];
                sprintf(key, "%d", number);
                int index = findCard(key);
                if (index == -1)
                    printf("Kart oldsongui!\n");
                else
                    rechargeCard(&cards[index]);
                break;
            }
            case 5: payFare(); break;
            case 6: sortCards(); break;
            case 7:
                printf("Niit uldegdel: %.2f tugrug\n",
                       calculateTotalRecursive(0));
                break;
            case 8: showTransactions(); break;
            case 9: deactivateCard(); break;
            case 0:
                saveCards();
                saveTransactions();
                printf("Medeelel hadgalagdlaa. Bayartai!\n");
                break;
            default:
                printf("Buruu songolt! Dahin oruulna uu.\n");
        }
    } while (choice != 0);

    return 0;
}

