#include <stdio.h>
#include <string.h>
#include "MIDI_header.h"
#include <soundio/endian.h>
#include <soundio/soundio.h>

int beep(float freq, int len);

// Run: gcc main.c beep.o libsoundio.so.2 -lm
unsigned int menu();
int openFile(const char *address);
int openTXT(const char *address);
int openMIDI(const char *address);
int displayFileName(const char *address);

int isCorrupted_MIDIFile(FILE *file);
int playMIDI(FILE *file);

int main(int argc, char **argv)
{
    printf("%s\n", "Play MIDI Files!");
    int len = beep(500.0f, 1000);

    if (argc < 2)
    {
        unsigned int choice;
        while ((choice = menu()) != 0)
        {
            if (choice == 1 || choice == 2)
            {
                printf("%s", "Please Enter the address:\n");
                char address[100];
                // scanf("%99s", address); // .99s نباشه؟
                fgets(address, 99, stdin);
                openFile(address);
            }
            else if (choice == 3)
            {
                /* Log */
            }
        }
    }
    else if (argc == 2)
        openFile(argv[1]);
    else
        printf("%s\n", "Usage: `./a.out <midi file address>` or just run `./a.out` to see the menu");

    return 0;
}

unsigned int menu()
{
    printf("%s\n%s\n%s\n%s\n", "Select one of these:",
           "1- Play a .txt File", "2- Play a binary File (.midi)", "0- Exit the app");
    unsigned int choice;
    scanf("%d", &choice);

    return choice;
}
int openFile(const char *address)
{
    unsigned int midilen = strlen(".midi"); // 5
    unsigned int midlen = strlen(".mid");   // 4
    unsigned int txtlen = strlen(".txt");   // 4

    unsigned int len = strlen(address);
    if (strcmp(&address[len - midilen], ".midi") == 0 || strcmp(&address[len - midlen], ".mid") == 0)
        return openMIDI(address);
    else if (strcmp(&address[len - txtlen], ".txt") == 0) // len-txtlen = len-4
        return openTXT(address);
}
int displayFileName(const char *address)
{
    char fileName[100];
    strcpy(fileName, address); // strsep
    char *token = strtok(fileName, "/");
    while (token != NULL)
        token = strtok(NULL, "/");
    printf("%s`%s` ...\n", "Playing ", fileName + strlen(fileName) + 1);
}
int openTXT(const char *address)
{
    FILE *fptr;
    if ((fptr = fopen(address, "rbx")) == NULL)
    {
        printf("%s\n", "couldn't open the txt file");
        return 1;
    }
    else
    {
        displayFileName(address);

        size_t nfreq = 99;
        miditxtfile midi[nfreq];
        miditxtfile *p = midi;

        /*
            -N G4 -d 500
            -n -N C4 -d 500
        */
        char sign[3];
        double value;
        fscanf(fptr, "%s %lf", sign, &value);

        while (!feof(fptr))
        {
            if (strcmp("-N", sign) == 0)
            {
                double k = C3;
                (*p).freq = value;
            }
            else if (strcmp("-d", sign) == 0)
            {
                (*p).len = value;
            }
            else if (strcmp("-n", sign) == 0)
            {
                p++;
            }
            fscanf(fptr, "%s %lf", sign, &value);
        }

        for (size_t i = 0; i < nfreq; i++)
        {
            beep(midi[i].freq, midi[i].len);
        }
        fclose(fptr);
        return 0;
    }
}

void WriteVarLen(register long value, FILE *outfile)
{
    register long buffer;
    buffer = value & 0x7f;
    while ((value >>= 7) > 0)
    {
        buffer <<= 8;
        buffer |= 0x80;
        buffer += (value & 0x7f);
    }
    while (true)
    {
        putc(buffer, outfile);
        if (buffer & 0x80)
            buffer >>= 8;
        else
            break;
    }
}
int ReadVarLen(FILE *infile)
{
    register int value;
    register char c;
    if ((value = getc(infile)) & 0x80)
    {
        value &= 0x7f;
        do
            value = (value << 7) + ((c = getc(infile)) & 0x7f);
        while (c & 0x80);
    }
    return value;
}

int openMIDI(const char *address)
{
    FILE *fptr;
    if ((fptr = fopen(address, "rbx")) == NULL)
    {
        printf("%s\n", "couldn't open the file");
        return 1;
    }
    else
    {
        displayFileName(address);

        HeaderChunk hc = {"", 0, 0, 0, 0};
        fread(&hc, sizeof(HeaderChunk), 1, fptr);

        printf("%-15s%-15s%-15s\n", "HeaderType", "Length", "Data");
        printf("%-15s%-15u%hu %hu %hu\n", hc.type, hc.length, hc.format, hc.tracks, hc.division);

        fclose(fptr);
        return 0;
    }
}

// returns 0 if integrated and healthy and ERROR_CODE if it's not
int isCorrupted_MIDIFile(FILE *file)
{

    return 0; // is integrated/healthy
}

int playMIDI(FILE *file)
{

    return 0;
}

/*

    char address[100];
    if (argc > 1) {
        strcpy(address, argv[1]);
    } else {
        puts("Enter the MIDI file's address:");
        /* *address = */
/* fgets(address ,99 , stdin);
}
FILE* file = fopen (address, "rb");
if (file == NULL)  {
printf("%s %s\n", "couldn't read the file from: ", address);
return 1; // the appropriate number for failing to read a file
}

// test the MIDI file integrity
int integrityStatusCode = 0;
if ((integrityStatusCode = isCorrupted_MIDIFile(file)) ) {
printf ("%s%d\n", "file is curropted with the status code ", integrityStatusCode);
return 1;
}

if ( playMIDI(file) ) {
printf ("%s\n", "Error while playing the file ");
return 1;
}

fclose(file);
puts ("Read the MIDI file successfully");

*/