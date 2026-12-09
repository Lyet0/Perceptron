void generationAleatoire(groupe * population)
{
	population->nombre=NBPOPULATION;
	population->membres=malloc(1000*sizeof(circuit));
	int pif;
	bool gene_verif[40];
	for (int i=0;i<NBPOPULATION;i++){
		for (int q=0;q<40;q++ ){
			(population->membres[i]).gene[q]=41;
			gene_verif[q]=false;
		}
		for (int j=0;j<40;j++ ){
			while((population->membres[i]).gene[j]==41){
				pif=rand()%40;
				if (gene_verif[pif]==false){
					(population->membres[i]).gene[j]=pif;
					gene_verif[pif]=true;
				}

			}
		}

			
}		
}

void generationAleatoire(groupe * population)
{
	population->nombre=NBPOPULATION;
	population->membres=malloc(NBPOPULATION*sizeof(circuit));
	for(int i = 0; i < NBPOPULATION; i++){
		for(int j = 0; j < MAX; j++){
			population->membres[i].gene[j] = j;
		}
		for(int j = 0; j < MAX; j++){
			int r = rand() % MAX;
			int temp = population->membres[i].gene[j];
			population->membres[i].gene[j] = population->membres[i].gene[r];
			population->membres[i].gene[r] = temp;
		}
	}
}

int evaluation(groupe *population)
{
    int best = 0;
    for (int i = 0; i < population->nombre; i++) {
        calculDistance(&population->membres[i]);
        if (population->membres[i].score < population->membres[best].score) {
            best = i;
        }
    }
    population->best = best;

    double entropy = 0.0;
    for (int k = 0; k < MAX; k++) {
        for (int j = 0; j < MAX; j++) {
            int cvj = 0;
            for (int i = 0; i < population->nombre; i++) {
                if (population->membres[i].gene[j] == k) {
                    cvj++;
                }
            }
            if (cvj > 0) {
                double p = (double)cvj / population->nombre;
                entropy -= p * log2(p);
            }
        }
    }

    population->entropy = (int)(entropy * 1000.0);
    return population->membres[best].score;
}

void selection(groupe * population, groupe * parents)
{
	int tab[NBPARENTS];
	for(int i = 0; i < NBPARENTS; i++){
		int tab[i] = 0; 
		int a = 1;
		for(int j = 0; j < population->nombre; j++){
			if(population->membres[j].score < population->membres[tab[i]].score){
				for(int k = 0; k < i; k++){
					if(tab[k] == j){
						a = 0;
					}
				}
				if(a == 1){
					tab[i] = j;
				}
			}
		}
		parents->membres[i] = population->membres[tab[i]];
	}
}
void reproduction(groupe * population, groupe parents)
{
	bool deja_la[MAX-1];
	for (int i=0; i<population->nombre;i++) {
		int *p1=parents.membres[rand()%parents.nombre].gene;
		int *p2=parents.membres[rand()%parents.nombre].gene;
		int c1=rand()%MAX-2;
		int c2=rand()%MAX-1;
		circuit fils=population->membres[i];
		for (int q=0;q<MAX-1;q++ ){
			deja_la[q]=false;
		}
		for (int j=c1; j<c2;j++){
			fils.gene[i]=p1[i];
			deja_la[fils.gene[i]]=true; 
			}
		int pos=0;
			for (int j=0; j<MAX-1;j++){
				if ((deja_la[p2[j]]==false) && (pos<MAX)){
					while (pos>=c1 && pos<=c2){
					pos++;
					}
					fils.gene[pos]=p2[pos];
					deja_la[fils.gene[pos]]=true; 
				}
			}
		population->membres[i]=fils;
	}
}







void reproduction(groupe * population, const groupe *parents)
{
	for(int i = 0; i < population->nombre; i++){
		int p1 = rand() % NBPARENTS;
		int p2 = rand() % NBPARENTS;
		while (p2 == p1) {
			p2 = rand() % NBPARENTS;
		}
		int crossover_point1 = rand() % (MAX / 2);
		int crossover_point2 = crossover_point1 + (MAX / 2);

		for (int j = 0; j < MAX; j++){
			population->membres[i].gene[j] = -1;
		}

		for (int j = crossover_point1; j < crossover_point2; j++){
			population->membres[i].gene[j] = parents->membres[p1].gene[j];
		}

		for (int j = 0; j < crossover_point1; j++){
			for (int k = 0; k < MAX; k++){
				if(parents->membres[p2].gene[j] != population->membres[i].gene[j]){
					population->membres[i].gene[j] = parents->membres[p2].gene[j];
				}
			}
		}
		for (int j = crossover_point2; j < MAX; j++){
			for (int k = 0; k < MAX; k++){
				if(parents->membres[p2].gene[j] != population->membres[i].gene[j]){
					population->membres[i].gene[j] = parents->membres[p2].gene[j];
				}
			}
		}
	}
}

//===============================================
void mutation(groupe * population)
{
	for (int i = 0; i < population->nombre; i++) {
		for (int j =0; j < MAX*MUTATION_RATE; j++) {
			int r1 = rand() % MAX;
			int r2 = rand() % MAX;
			int temp = population->membres[i].gene[r1];
			population->membres[i].gene[r1] = population->membres[i].gene[r2];
			population->membres[i].gene[r2] = temp;
		}
	}
}


