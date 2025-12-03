#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>

#define MAX 5000

typedef struct seq_s
{
    int len;
    int tab[MAX];
} seq;


void lecture_pb(seq* seq_p)
{
    int l = 0;
    int c;
    int val;

    while (!feof(stdin)) {
        c = getc(stdin);
        scanf("%d ", &val);

        if (c == 'R') {
        }
        else if (c == 'L') {
            val = -val;
        } else {
            assert(false);
        }

        seq_p->tab[l] = val;
        l++;
    }
    seq_p->len=l;
}

void affiche(seq *seq_p)
{
    for (int i=0; i<seq_p->len; i++) {
        printf("%d -> [%d]\n", i, seq_p->tab[i]);
    }
}



int analyse_pb_part1(seq *seq_p)
{
    int dial = 50;
    int count = 0;
    for (int i=0; i<seq_p->len; i++) {

        dial += seq_p->tab[i];
        dial %= 100;
        if (dial == 0) {
            count++;
            printf("passage par zéro : %d\n", count);
        }
    }
    return count;
}


int analyse_pb_part2(seq *seq_p)
{
    int dial = 50;
    int count = 0;
    for (int i=0; i<seq_p->len; i++) {

        int num = abs(seq_p->tab[i]);
        int sign = num / seq_p->tab[i];

        for (int click=0; click<num; click++) {
            dial += sign;
            dial %= 100;
            if (dial == 0) {
                count++;
            }
        }
        // printf("dial %d -> [%d]\n", i, dial);
        printf("dial %d: c%d ->  [%d], count %d\n", i, seq_p->tab[i], dial, count);
    }
    return count;
}

int analyse_pb_part2_opt(seq *seq_p)
{
    int dial = 50;
    int count = 0;
    for (int i=0; i<seq_p->len; i++) {
        int lcount = 0;
        bool zero = dial == 0;

        dial += seq_p->tab[i];

        if (dial == 0) {
            lcount = 1;
        } else if (dial > 0) {
            lcount = dial / 100;
            dial = dial % 100;
        } else {
            lcount = (-dial-1) / 100 + 1;
            dial += 100 * lcount;

            if (zero) {
                // ne pas recompter le zero où on était
                lcount--;
            } else if (dial == 0) {
                lcount++;
            }
            if (dial < 0) {
                printf("Erreur, dial %d, lcount %d, et clicks %d\n", dial, lcount, seq_p->tab[i]);
            }
        }
        count += lcount;
        printf("dial %d: c%d ->  [%d], count %d\n", i, seq_p->tab[i], dial, count);
    }
    return count;
}




int main(void)
{
    int res;
    seq pb;
    lecture_pb(&pb);
    // affiche(&pb);
    res = analyse_pb_part1(&pb);
    printf("La reponse part 1 est %d\n", res);
    res = analyse_pb_part2(&pb);
    printf("La reponse part 2 est %d\n", res);
    int reso = analyse_pb_part2_opt(&pb);
    printf("La reponse part 2 opt est %d\n", reso);
    assert (res == reso);
}
