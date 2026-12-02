/* { dg-do compile } */
/* { dg-options "-O2 -mfdpic -fbranch-count-reg" } */

/* A loop body too long for the LOOP instruction's 8-bit end offset must not
   become a hardware loop in FDPIC code: the assembler would relax it into a
   sequence that loads the loop end as an absolute address, which nothing
   relocates in FDPIC code, so the body would run only once.  */

#define S(n) x = x * k + (x >> ((n) % 7 + 1)) + s[i + (n) % 5];
#define S8(n) S(n) S(n + 1) S(n + 2) S(n + 3) S(n + 4) S(n + 5) S(n + 6) S(n + 7)

void
f (unsigned *d, const unsigned *s, int n, unsigned k)
{
  int i;

  for (i = 0; i < n; ++i)
    {
      unsigned x = s[i];

      S8 (0) S8 (8) S8 (16) S8 (24) S8 (32) S8 (40)
      d[i] = x;
    }
}

/* { dg-final { scan-assembler-not "\tloop" } } */
