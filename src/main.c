#include "../include/integrators.h"
#include "../include/random.h"
#include "../include/simulacion.h"

int FLAG = 0;

	// Núcleo del programa
int main(void) {
	init_random();
	char filename[100];
	char filename_xyz[100];
	//Particle1D part;
	//int i, j;

	//double etas[] = { 0.1, 1.0, 10.0 };
	//double hs[] = { 1e-4, 1e-3, 1e-2, 1e-1 };
	//double t_final = 15000.0;
	//double t_term = 0;

	/*
	// Primer objetivo	
	for (FLAG = 0; FLAG < 3; FLAG++) { //Recorro las flags
		for (i = 0; i < 3; i++) { //Recorro las etas
			for (j = 0; j < 4; j++) { //Recorro las hs
				double eta = etas[i];
				double h = hs[j];

				//Reiniciamos particula
				part.x = 0.0;
				part.p = 0.0;

				//Termalizamos (descartamos)
				t_term = thermalization(&part, eta, h, FLAG);
				//Nombre archivo unico simulacion
				sprintf(filename, "resultados/data_alg%d_eta%.1f_h%.4f.dat", FLAG, eta, h);

				//Ejecutar la medida
				equipartition(&part, t_final, h, eta, filename, t_term);

				printf("Simulacion completada con algortmo %d eta=%.1f h=%.4f\n", FLAG, eta, h);
			}
		}
	}*/

	/*
	// Segundo objetivo
	FLAG = 2; // Verlet
	double h = 0.01;
	double t_final;

	double etas2[] = { 0.01, 0.05, 0.1, 0.15, 0.2, 0.25, 0.3, 0.35, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 2.0, 3.0, 4.0, 5.0 };
	double A[] = { 0.5, 1.0, 2.0 };

	for (int i = 0; i < 19; i++) {
		for (int j = 0; j < 3; j++) {
			double eta = etas2[i];
			double A2 = A[j];

			// Partícula en el fondo del pozo derecho
			part.x = 1.0;
			part.p = 0.0;

			// Termalización
			long long pasos_termalizacion = 300000; // Pasos previos sin fprintf
			for (long long step = 0; step < pasos_termalizacion; step++) {
				// Llamas al paso de integración del doble pozo
				step_verlet_gjf2(&part, eta, h, A2);
			}
			
			// Nombre de archivo único que incluye eta y A
			sprintf(filename, "resultados/doblepozo_eta%.2f_A%.1f.dat", eta, A2);

			// Medida y simulación
			if(eta >= 0.1){
				if (A2 >= 2.0) {
					t_final = 1000000.0;  // Grande para que atraviese más la barrera
				}
				else {
					t_final = 600000.0;
				}
			}
			else{
				t_final = 3000000.0; // Necesitamos más tiempo para las etas pequeñas para que podamos asegurar que el sistema ha termalizado.
			}
			equipartition2(&part, t_final, h, eta, A2, filename);

			printf("Simulacion completada eta=%.2f A=%.1f\n", eta, A2);
		}
		}
		simular_fuerza_constante(&part, 1000000.0, h, 1.0, 1.0);
		return 0;
	}
	*/
	
	 //Tercer objetivo

	double h = 0.005;
	double t_final=60000;
	int N[]= {4, 8, 16, 32, 64};
	double eta=0.1;
	
	for (int i = 0;i<5;i++) { //Un primer bucle para ir en todos los valores de N
		const int Nact=N[i];
		Particle3D polymer[N_MAX];
		//Iniciamos el polímero.
		for (int j = 0; j < Nact; j++) {
			polymer[j].r[0] = j * B_LEN; // extendido en el eje x con distancia entre particulas b_len
			polymer[j].r[1] = 0.0;
			polymer[j].r[2] = 0.0;

			polymer[j].p[0] = 0.0;
			polymer[j].p[1] = 0.0;
			polymer[j].p[2] = 0.0;

			polymer[j].f[0] = 0.0;
			polymer[j].f[1] = 0.0;
			polymer[j].f[2] = 0.0;
		}
		
		// Termalización
			long long pasos_termalizacion = 50000; // Pasos previos sin fprintf
			for (long long step = 0; step < pasos_termalizacion; step++) {
				step_verlet_gjf_polymer(polymer, eta, h, Nact);
			}
			//Nombre del archivo
			sprintf(filename, "resultados/polimero_N%d_eta%.1f.dat", Nact, eta);
			//Nombre del archivo 3D
			sprintf(filename_xyz, "resultados/polimero_N%d_eta%.1f.xyz", Nact, eta);

			//Simulamos
			objetivo3(polymer, t_final, h, eta, filename, Nact, filename_xyz);

			//Guardamos en el archivo
			printf("Completado N = %d -> Guardado en: %s\n", Nact, filename);

	}

	crear_rg2media();

	/*Particle3D polymer[N_MAX];
	int N_f = 4;
	sprintf(filename, "resultados/fuerza_N%d_eta%.1f.dat", N_f, eta);
	simular_polimero_fuerza(polymer, N_f, 60000.0, h, eta, filename);
	*/

	return 0;
}
