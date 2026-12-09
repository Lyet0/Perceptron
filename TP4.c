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
