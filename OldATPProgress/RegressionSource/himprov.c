#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define SKIPBLANKS(s) while (*s == ' ') ++s
#define SKIPPOSFLT(s) while (isdigit(*s) || *s == '.') ++s
#define MAXLINELEN 64

static double ratio (char *s);

/* =================================== */

int main (int argc, char *argv[])
{
  char   line[MAXLINELEN];
  FILE   *fp;
  double prod = 1.0, sum = 0.0, r;
  int    n = 0;

  if (argc != 2)
  {
    printf("USAGE: %s { <filename> | - }\n", argv[0]);
    printf("(- signifies that input is read from stdin)\n");
    exit(1);
  }

  if (strcmp(argv[1],"-") == 0)
    fp = stdin;
  else
  {
    fp = fopen(argv[1],"r");

    if (fp == NULL)
    {
      printf("%s: ERROR: can't read file \"%s\"\n", argv[0], argv[1]);
      exit(1);
    }
  }

  while (fgets(line,MAXLINELEN,fp))
  {
    r =  ratio(line);

    prod *= r;
    sum  += r;

    n++;
  }

  if (n > 0)
    printf("%8.6f %8.6f\n", pow(prod,(double)1 / (double)n), sum / (double) n);
  else
    printf("1.0 1.0\n");

  exit(0);
}

/* --- RATIO --- */
static double ratio (char *s)
{
  double tOld, tNew;

  SKIPBLANKS(s);

  tOld = ceil(atof(s));

  if (tOld < 1.0)
    tOld = 1.0;

  SKIPPOSFLT(s);
  SKIPBLANKS(s);

  tNew = ceil(atof(s));

  if (tNew < 1.0)
    tNew = 1.0;

  return tOld / tNew;
}
