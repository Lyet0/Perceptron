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
