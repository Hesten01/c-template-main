#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Configurable data
#define LINE_SIZE 100

const char *PARTS[] = {"hydraulic pump", "PLC module", "servo motor"};
const char STORE_GREETING[] =
    "Hej. Welcome to the spare parts inventory!\n";
const char STORE_QUESTION[] = "Which part do you need? ";
const char STORE_REPLY_POSITIVE[] = "I have got %s here for you 😊. Bye!\n";
const char STORE_REPLY_NEGATIVE[] =
    "I am afraid we don't have any %s in the inventory 😔\n";
const char *USER_QUESTIONS[] = {
    "Do you actually have any parts?",
    "Is there anything in stock at all?",
};
const char STORE_REPLY_NUMBER_OF_PARTS[] = "We have %lu part(s)!\n";

// Program logic
bool user_asked_a_question = false;

int main(void) {
  printf(STORE_GREETING);
  while (true) { // Program exits through return
    printf("%s ", STORE_QUESTION);
    char line[LINE_SIZE];
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0'; // replace newline

    // Part check
  for (size_t i = 0; i < sizeof(PARTS)/sizeof(PARTS[0]); ++i) {
      if (strcmp(PARTS[i], line) == 0) {
        printf(STORE_REPLY_POSITIVE, line);
        return EXIT_SUCCESS;
      }
    }

    // Other question check
  for (size_t i = 0; i < sizeof(USER_QUESTIONS)/sizeof(USER_QUESTIONS[0]); ++i) {
      if (strcmp(USER_QUESTIONS[i], line) == 0) {
        user_asked_a_question = true;
        printf(STORE_REPLY_NUMBER_OF_PARTS, sizeof(PARTS)/sizeof(PARTS[0]));
        for (size_t i = 0; i < sizeof(PARTS)/sizeof(PARTS[0]); ++i)
          puts(PARTS[i]);
        break;
      }
    }

    // If it was not a user question, then it must have been a part
    if (!user_asked_a_question) {
      printf(STORE_REPLY_NEGATIVE, line);
      user_asked_a_question = false;
    }
  }
}