#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define DECK_SIZE 52

void printRules(void);
void shuffle(int array[], int length);
void printCard(int card);
int calculateScore(int const hand[], int numCards);

int main(){
    srand(time(NULL));

    int choice;
    int cards[DECK_SIZE];

    do{
        printf("\n\n-----Welcome to blackjack game-----\n");
        printf("\n1. Start Game\n");
        printf("2. Rules\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d",&choice);
        
        switch (choice)
        {
        case 1:

        for (int i = 0; i < DECK_SIZE; i++)
    {
        cards[i]=i;
    }
        shuffle(cards,DECK_SIZE);
        printf("\n");

        int playerHand[11];
        int dealerHand[11];
        int playerCards=0, dealerCards=0, deckIndex=0;

        playerHand[playerCards++] = cards[deckIndex++];
        dealerHand[dealerCards++] = cards[deckIndex++];
        playerHand[playerCards++] = cards[deckIndex++];
        dealerHand[dealerCards++] = cards[deckIndex++];

        puts("Your cards:");
        printCard(playerHand[0]);
        printCard(playerHand[1]);
        int playerTotal = calculateScore(playerHand, playerCards);
        printf("\nYour score: %d\n",playerTotal);

        if (playerTotal == 21)
        {
            printf("BLACKJACK!\n");
        }
        
        puts("\nDealer's cards:");
        printCard(dealerHand[0]);
        int dealerVisibleScore = calculateScore(dealerHand, 1);
        printf("\nDealer's visible score: %d",dealerVisibleScore);
        printf("\nOne of the dealer's cards is face down.\n\n");

        while (playerTotal<21)
        {
            puts("1. Hit");
            puts("2. Stand");
            int choice2;
            scanf("%d",&choice2);

            if (choice2 == 1)
            {
                playerHand[playerCards++] = cards[deckIndex++];
                printCard(playerHand[playerCards-1]);
                playerTotal = calculateScore(playerHand, playerCards);
                printf("Your score: %d\n", playerTotal);

                if (playerTotal>21)
                {
                    puts("Bust! You lose!\n");
                }
            }
            else if (choice2 == 2)
            {
                break;
            }
            else
            {
                printf("Invalid selection\n");
            }
        } 

        if (playerTotal <= 21)
        {
            printCard(dealerHand[1]);
            int dealerTotal = calculateScore(dealerHand, dealerCards);
            printf("Dealer's score: %d\n",dealerTotal);

            while (dealerTotal<17)
         {
            dealerHand[dealerCards++] = cards[deckIndex++];
            printCard(dealerHand[dealerCards-1]);
            dealerTotal = calculateScore(dealerHand, dealerCards);
            printf("Dealer's score: %d\n",dealerTotal);            
         }

         int playerBlackjack = (playerTotal == 21 && playerCards == 2);
         int dealerBlackjack = (dealerTotal == 21 && dealerCards == 2);

         if (playerBlackjack && dealerBlackjack)
         {
            printf("Push (Tie)!\n");
         }
         else if (playerBlackjack)
         {
            printf("Blackjack! You win!\n");
         }
         else if (dealerBlackjack)
         {
            printf("Dealer has Blackjack! Dealer wins!\n");
         }
         else if (dealerTotal>21 || playerTotal>dealerTotal)
         {
            printf("You win!\n");
         }
         else if (dealerTotal>playerTotal)
         {
            printf("Dealer wins!\n");
         }
         else if (dealerTotal == playerTotal)
         {
            printf("Push (Tie)!\n");
         }
        }
        break;

        case 2:
        printRules();
        break;

        case 0:
        break;

        default: printf("Please enter a valid number.\n");
        }
    }while (choice!=0);
    return 0;
}

void printRules(void){
    puts("=== BLACKJACK RULES ===");
    puts("- Goal: Get as close to 21 as possible without going over.");
    puts("- Number cards (2-10) count as their face value.");
    puts("- Face cards (J, Q, K) count as 10 points.");
    puts("- Aces count as 11 or 1 (automatically adjusts to prevent busting).");
    puts("- Both player and dealer start with 2 cards (1 dealer card is hidden).");
    puts("- Player chooses to Hit (draw a card) or Stand (end turn).");
    puts("- Going over 21 is a Bust and results in an immediate loss.");
    puts("- Dealer must hit until reaching at least 17.");
    puts("- Closest hand to 21 wins; equal totals result in a Tie.");
    puts("=======================");
}

void shuffle(int array[], int length){

    for (int i = 0; i < length; i++)
    {
        int swap_index = rand() % length;
        int temp = array[i];
        array[i] = array[swap_index];
        array[swap_index] = temp;
    }
}

void printCard(int card){

    if (card % 13 == 0)
    {
        printf("Ace");
    }
    else if (card % 13 >= 1 && card % 13 <= 9)
    {
        printf("%d",card % 13 + 1);
    }
    else if (card % 13 >= 10)
    {
        switch (card % 13)
        {
        case 10:
        printf("Jack");
        break;
        case 11:
        printf("Queen");
        break;
        case 12:
        printf("King");
        break;
        } 
    }

    if (card / 13 == 0)
    {
        printf(" of Spades");
    }
    else if (card / 13 == 1)
    {
        printf(" of Hearts");
    }
    else if (card / 13 == 2)
    {
        printf(" of Diamonds");
    }
    else if (card / 13 == 3)
    {
        printf(" of Clubs");
    }
    printf("\n");
}

int calculateScore(int const hand[], int numCards){
    int score=0, aceCount=0;

    for (int i = 0; i < numCards; i++)
    {
        if (hand[i] % 13 == 0)
        {
            score += 11;
            aceCount++;
        }
        else if (hand[i] % 13 >= 10)
        {
            score += 10;
        }
        else
        {
            score += (hand[i] % 13 + 1);
        }
    }
    while (aceCount>0 && score>21)
        {
            score -= 10;
            aceCount--;
        }
    return score;
}