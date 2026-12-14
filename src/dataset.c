#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/dataset.h"

#define TAILLE_LIGNE 4096

struct dataset *creation_dataset(int n, int dim) {
    if (n < 0 || dim < 0) {
        return NULL;
    }
    struct dataset *d = malloc(sizeof(struct dataset));
    if (d == NULL) {
        return NULL;
    }
    d->n = n;
    d->dim = dim;
    if (n < 1) {
        d->caracteristiques = malloc(sizeof(double) * 1);
        d->labels = malloc(sizeof(int) * 1);
    }
    else{
        d->caracteristiques = malloc(sizeof(double) * n);
        d->labels = malloc(sizeof(int) * n);
    }
    if (d->caracteristiques == NULL || d->labels == NULL) {
        free(d->caracteristiques);
        free(d->labels);
        free(d);
        return NULL;
    }
    for (int i = 0; i < n; i++) {
        if (dim > 0) {
            d->caracteristiques[i] = malloc(sizeof(double) * dim);
        }
        else {
            d->caracteristiques[i] = malloc(sizeof(double) * 1);
        }
        if (d->caracteristiques[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(d->caracteristiques[j]);
            }
            free(d->caracteristiques);
            free(d->labels);
            free(d);
            return NULL;
        }
    }
    return d;
}

void liberation_dataset(struct dataset *d) {
    if (d != NULL){
        if (d->caracteristiques != NULL) {
            for (int i = 0; i < d->n; i++) {
                free(d->caracteristiques[i]);
            }
        }
        free(d->caracteristiques);
        free(d->labels);
        free(d);
    }
}

static int lire_ligne(FILE *f, char *buf) {
    if (fgets(buf, TAILLE_LIGNE, f) == NULL) {
        return 0;
    }
    return 1;
}

static int ligne_vide(const char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] != ' ' && s[i] != '\n') {
            return 0;
        }
    }
    return 1;
}


struct dataset *charge_dataset(const char *path) {
    FILE *f = fopen(path, "r");
    if (f == NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir '%s'\n", path);
        return NULL;
    }
    char ligne[TAILLE_LIGNE];
    int n = 0, colonnes = 0, num = 0, r;

    while ((r = lire_ligne(f, ligne)) != 0) {
        num++;
        if (!ligne_vide(ligne)) {
            int k = 1;
            int nv = 0; int npv = 0; int nb = 0;
            for (int i = 0; ligne[i] != '\0'; i++) {
                if (ligne[i] == ',') {
                    k++;
                    nv++;
                }
                if (ligne[i] == ';') {
                    k++;
                    npv++;
                }
                if (ligne[i] == '|') {
                    k++;
                    nb++;
                }
            if ((nv * npv + npv * nb) != 0) {
                fprintf(stderr, "Erreur : plusieurs separateurs sont utilises (separateurs pris en compte : ','  ';'  '|')\n");
                fclose(f);
                return NULL;
            }
            }
            if (n == 0) {
                colonnes = k;
            }
            if (k != colonnes || k < 2) {
                fprintf(stderr, "Erreur : a la ligne %d, il y a %d colonnes au lieu de %d colonnes, ou au moins 2\n", num, k, colonnes);
                fclose(f);
                return NULL;
            }
            n++;
        }
    }
    if (n == 0) {
        fprintf(stderr, "Erreur : fichier vide\n");
        fclose(f);
        return NULL;
    }

    int dim = colonnes - 1;
    struct dataset *d = creation_dataset(n, dim);
    if (d == NULL) {
        fprintf(stderr, "Erreur : allocation impossible\n");
        fclose(f);
        return NULL;
    }

    rewind(f);
    num = 0;
    int i = 0;
    while (i < n && lire_ligne(f, ligne) == 1) {
        num++;
        if (!ligne_vide(ligne)) {
            char *p = ligne;
            for (int j = 0; j <= dim; j++) {
                char *fin;
                double v = strtod(p, &fin);
                while (*fin == ' ' || *fin == '\t') {
                    fin++;
                }
                int fin_ok;
                if (j < dim) {
                    fin_ok = (*fin == ',' || *fin == ';' || *fin == '|');
                }
                else {
                    fin_ok = (*fin == '\0' || *fin == '\n' || *fin == '\r');
                }                
                if (fin == p || !fin_ok) {
                    fprintf(stderr, "Erreur : a la ligne %d et a la colonne %d, nous n'avons pas un nombre\n", num, j + 1);
                    liberation_dataset(d);
                    fclose(f);
                    return NULL;
                }
                if (j < dim) {
                    d->caracteristiques[i][j] = v;
                    p = fin + 1;
                }
                else {
                    if (v != 0.0 && v != 1.0) {
                        fprintf(stderr, "Erreur : a la ligne %d le  label est de %g \n", num, v);
                        liberation_dataset(d);
                        fclose(f);
                        return NULL;
                    }
                    d->labels[i] = (int)v;
                }
            }
            i++;
        }
    }
    fclose(f);
    return d;
}

void shuffle(struct dataset *d) {
    for (int i = d->n - 1; i > 0; i--) {
        int r = rand() % (i + 1);
        double *ligne = d->caracteristiques[i];
        d->caracteristiques[i] = d->caracteristiques[r];
        d->caracteristiques[r] = ligne;
        int label = d->labels[i];
        d->labels[i] = d->labels[r];
        d->labels[r] = label;
    }
}

int separation_dataset(const struct dataset *src, double ratio, struct dataset **train, struct dataset **test) {
    *train = NULL;
    *test = NULL;
    if (src == NULL || !(ratio > 0.0 && ratio < 1.0)) {
        return -1;
    }
    int nt = (int)(src->n * ratio);
    if (nt < 1) {
        return -1;
    }
    *train = creation_dataset(nt, src->dim);
    *test = creation_dataset(src->n - nt, src->dim);
    if (*train == NULL || *test == NULL) {
        liberation_dataset(*train);
        liberation_dataset(*test);
        *train = *test = NULL;
        return -1;
    }
    for (int i = 0; i < src->n; i++) {
        struct dataset *cible;
        int k;
        if (i < nt) {
            cible = *train;
            k = i;
        }
        else {
            cible = *test;
            k = i - nt;
        }
        for (int j = 0; j < src->dim; j++) {
            cible->caracteristiques[k][j] = src->caracteristiques[i][j];
        }
        cible->labels[k] = src->labels[i];
    }
    return 0;
}

struct normalisation *calcul_normalisation(const struct dataset *d) {
    if (d == NULL || d->n < 1) {
        return NULL;
    }
    struct normalisation *p = malloc(sizeof(struct normalisation));
    if (p == NULL) {
        return NULL;
    }
    p->dim = d->dim;
    if (d->dim > 0) {
        p->min = malloc(sizeof(double) * d->dim);
        p->max = malloc(sizeof(double) * d->dim);
    }
    else {
        p->min = malloc(sizeof(double) * 1);
        p->max = malloc(sizeof(double) * 1);
    }
    if (p->min == NULL || p->max == NULL) {
        liberation_normalisation(p);
        return NULL;
    }
    for (int j = 0; j < d->dim; j++) {
        p->min[j] = p->max[j] = d->caracteristiques[0][j];
        for (int i = 1; i < d->n; i++) {
            double v = d->caracteristiques[i][j];
            if (v < p->min[j]) {
                p->min[j] = v;
            }
            if (v > p->max[j]) {
                p->max[j] = v;
            }
        }
    }
    return p;
}

void normalisation_dataset(struct dataset *d, const struct normalisation *p) {
    for (int i = 0; i < d->n; i++) {
        for (int j = 0; j < d->dim; j++) {
            double etendue = p->max[j] - p->min[j];
            if (etendue == 0.0) {
                d->caracteristiques[i][j] =  0.0 ;
            }
            else {
                d->caracteristiques[i][j] = (d->caracteristiques[i][j] - p->min[j]) / etendue;
            }
        }
    }
}

void liberation_normalisation(struct normalisation *p) {
    if (p != NULL){
        free(p->min);
        free(p->max);
        free(p);
    }
}
