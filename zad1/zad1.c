
/*
4.fja
za racunanje relativnoj br bodova
*/

/*
1. Napisati program koji prvo proèita koliko redaka ima
datoteka, tj. koliko ima studenata zapisanih u datoteci. 
Nakon toga potrebno je dinamièki alocirati prostor za niz 
struktura studenata (ime, prezime, bodovi) i uèitati iz 
datoteke sve zapise. Na ekran ispisati ime, prezime, 
apsolutni i relativni broj bodova. Napomena: Svaki redak 
datoteke sadrži ime i prezime studenta, te broj bodova na 
kolokviju. relatvan_br_bodova = br_bodova/max_br_bodova*100
*/
#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define MAX_DULJINA_RETKA 1000

typedef struct student {
	char ime[50];
	char prezime[50];
	double bodovi;
}St;

//fja za brojenje redaka u datoteci
int BrRedaka(FILE* fp)
{
	int brojac = 0;
	char RedDatoteke[MAX_DULJINA_RETKA];
	while (fgets(RedDatoteke, sizeof(RedDatoteke), fp) != NULL)
		brojac++;

	return brojac;
}


int main()
{
	FILE* fp = NULL;
	St* studenti = NULL;
	int brojStudenata = 0;
	double maxBodovi = 0.0;

	//otvaranje datoteke
	fp = fopen("studenti.txt", "r");
	if (fp == NULL)
	{
		printf("ne moze se otvoriti datoteka\n");
		return 1;
	}
	//printf("datoteka otvorena");


	//brojenje redaka
	brojStudenata = BrRedaka(fp);
	//printf("Br: %d\n", brojStudenata);
	rewind(fp); //vraca pokazivac na pocetak datoteke

	//dinamicka alokacija memorije
	studenti = (St*)malloc(brojStudenata * sizeof(St));
	if (studenti == NULL)
	{
		printf("neuspjesna alokacija memorije\n");
		fclose(fp);
		return 1;
	}

	//ucitavanje podataka iz datoteke
	for (int i = 0; i < brojStudenata; i++)
	{
		fscanf(fp, "%s %s %lf", studenti[i].ime, studenti[i].prezime, &studenti[i].bodovi);
		if (studenti[i].bodovi > maxBodovi)
			maxBodovi = studenti[i].bodovi;
	}

	for (int i = 0; i < brojStudenata; i++) {
		printf("%s %s %.2lf %.2lf \n", studenti[i].ime, studenti[i].prezime, studenti[i].bodovi, studenti[i].bodovi/maxBodovi*100);
	}

	fclose(fp);



	return 0;
}