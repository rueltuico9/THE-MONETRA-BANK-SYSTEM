void Timer() {
    int seconds = 2;

    while(seconds > 0){

          printf("\rProcessing");
          fflush(stdout);
          Sleep(1000);

          printf(".");
          fflush(stdout);
          Sleep(1500);

          printf(".");
          fflush(stdout);
          Sleep(1500);

          printf(".");
          fflush(stdout);
          Sleep(1500);

          seconds--;
    }
}

void printSlow(char *text) {

    for(int i = 0; text[i] != '\0'; i++)
    {
        putchar(text[i]);
        fflush(stdout);

        for(int j = 0; j < 19999000; j++) {


        }
    }
}

void clearInputBuffer() {
    int ch;

    while((ch = getchar()) != '\n' && ch != EOF);
}

int getInt(const char message[])
{
    char input[100];
    char *end;
    long value;

    while(1)
    {
        printf("%s", message);

        if(fgets(input, sizeof(input), stdin) == NULL)
        {
            return 0;
        }

        errno = 0;

        value = strtol(input, &end, 10);

        while(isspace((unsigned char)*end))
        {
            end++;
        }

        if(end == input || *end != '\0' ||
           errno == ERANGE ||
           value < -2147483647L - 1 ||
           value > 2147483647L)
        {
            printf("Invalid input! Enter a whole number.\n");
            continue;
        }

        return (int)value;
    }
}

double getDouble(const char message[])
{
    char input[100];
    char *end;
    double value;

    while(1)
    {
        printf("%s", message);

        if(fgets(input, sizeof(input), stdin) == NULL)
        {
            return 0;
        }

        errno = 0;

        value = strtod(input, &end);

        while(isspace((unsigned char)*end))
        {
            end++;
        }

        if(end == input || *end != '\0' ||
           errno == ERANGE || !isfinite(value))
        {
            printf("Invalid input! Enter a valid amount.\n");
            continue;
        }

        return value;
    }
}
void getText(const char message[], char text[], int size)
{
    while(1)
    {
        printf("%s", message);

        if(fgets(text, size, stdin) == NULL)
        {
            text[0] = '\0';
            return;
        }

        if(strchr(text, '\n') == NULL)
        {
            clearInputBuffer();
            printf("Input is too long!\n");
            continue;
        }

        text[strcspn(text, "\n")] = '\0';

        if(strlen(text) == 0)
        {
            printf("Input cannot be empty!\n");
            continue;
        }

        if(strpbrk(text, " \t") != NULL)
        {
            printf("Spaces are not allowed. Use underscores instead.\n");
            continue;
        }

        return;
    }
}

