#include <allegro5/allegro.h>
#include <allegro5/allegro_native_dialog.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
enum TWIST {PEDRA, PAPEL, TESOURA};
ALLEGRO_SAMPLE* trilha = NULL;
ALLEGRO_SAMPLE_INSTANCE* inst_trilha =NULL;
int pontos_cpu = 0, pontos_jogador = 0;
const int largura = 800;
const int altura = 900;
int imageXTesoura = 0, imageYTesoura = 0;
int imageXPedra = 0, imageYPedra = 0;
int imageXPapel = 0, imageYPapel = 0;

int score = 0;

int jokenpo(int choice)
{
	ALLEGRO_BITMAP* imageTesoura = NULL;
	ALLEGRO_BITMAP* imagePedra = NULL;
	ALLEGRO_BITMAP* imagePapel = NULL;
	imageTesoura = al_load_bitmap("tesoura.bmp");
	imageXTesoura = al_get_bitmap_height(imageTesoura);
	imageYTesoura = al_get_bitmap_width(imageTesoura);

	imagePedra = al_load_bitmap("pedra.bmp");
	imageXPedra = al_get_bitmap_height(imagePedra);
	imageYPedra = al_get_bitmap_width(imagePedra);

	imagePapel = al_load_bitmap("papel.bmp");
	imageXPapel = al_get_bitmap_height(imagePapel);
	imageYPapel = al_get_bitmap_width(imagePapel);


	ALLEGRO_FONT* font20 = al_load_font("arial.ttf", 20, NULL);
	int jogador = choice, cpu = 0;
	
	srand(time(NULL));
	cpu = rand() % 3; //gera um numero aleatorio
	switch (cpu)
	{
	case 0: al_draw_bitmap(imagePedra, (largura / 2) - 90, 200, 0); break;
	case 1:  al_draw_bitmap(imagePapel, (largura / 2) - 90, 200, 0); break;
	case 2: al_draw_bitmap(imageTesoura, (largura / 2) - 90, 200, 0); break;
	}
	if ((jogador == 0 && cpu == 2) || (jogador == 1 && cpu == 0) || (jogador == 2 && cpu == 1)) //verifica se o jogador venceu
	{
		pontos_jogador++;
		al_draw_textf(font20, al_map_rgb(0, 0, 0), largura / 2, 140, ALLEGRO_ALIGN_CENTRE, "PONTOS SEUS!");
		score += 100;

	}
	else if (jogador == cpu) //verifica se houve empate
	{
		al_draw_textf(font20, al_map_rgb(0, 0, 0), largura / 2, 140, ALLEGRO_ALIGN_CENTRE, "EMPATE!");
		
	}
	else
	{
		pontos_cpu++;
		al_draw_textf(font20, al_map_rgb(0, 0, 0), largura / 2, 140, ALLEGRO_ALIGN_CENTRE, "PONTOS DA CPU!");
		score -= 60;
	}

	return 0;
}

void ler() {
	FILE* file = fopen("score.txt", "r");
	int idade;

	if (file) {
		printf("\tDados lidos do arquivo:\n");
		while (fscanf(file, "%d", &idade) != -1)
			score = idade;
		fclose(file);
	}
	else
		printf("\nERRO ao abrir arquivo!\n");
}

int main() {
	FILE* file;

	ler();
	file = fopen("score.txt", "wb");

	
	//variveis do jogo
	

	bool twist[] = {false,false,false};

	bool fim = false;
	ALLEGRO_EVENT_QUEUE* fila_eventos = NULL;

	int posx=0, posy=0;



	int imageXTesouratap = 0, imageYTesouratap = 0;
	int imageXPedratap = 0, imageYPedratap = 0;
	int imageXPapeltap = 0, imageYPapeltap = 0;



	int contador = 0;
	int FPS = 60;
	int tela = 0;
	ALLEGRO_TIMER* timer = NULL;
	ALLEGRO_BITMAP* imageTesoura = NULL;
	ALLEGRO_BITMAP* imagePedra = NULL;
	ALLEGRO_BITMAP* imagePapel = NULL;
	ALLEGRO_BITMAP* imageTesouratap = NULL;
	ALLEGRO_BITMAP* imagePedratap = NULL;
	ALLEGRO_BITMAP* imagePapeltap = NULL;

//--------------------------------


	al_init();
	ALLEGRO_DISPLAY* Janela;
	Janela = al_create_display(largura, altura);
	al_set_window_title(Janela, "Jokenpo");


	//inicializacao de addons
	al_init_primitives_addon();
	al_init_font_addon();
	al_init_ttf_addon();
	al_init_image_addon();
	al_install_audio();
	al_init_acodec_addon();
	al_install_keyboard();
	al_install_mouse();
	al_reserve_samples(10);
	timer = al_create_timer(1.0 / FPS);
	
	imageTesoura = al_load_bitmap("tesoura.bmp");
	imageXTesoura = al_get_bitmap_height(imageTesoura);
	imageYTesoura = al_get_bitmap_width(imageTesoura);

	imageTesouratap = al_load_bitmap("tesouratap.bmp");
	imageXTesouratap = al_get_bitmap_height(imageTesouratap);
	imageYTesouratap = al_get_bitmap_width(imageTesouratap);
	
	imagePedra = al_load_bitmap("pedra.bmp");
	imageXPedra = al_get_bitmap_height(imagePedra);
	imageYPedra = al_get_bitmap_width(imagePedra);

	imagePedratap = al_load_bitmap("pedratap.png");
	imageXPedratap = al_get_bitmap_height(imagePedratap);
	imageYPedratap = al_get_bitmap_width(imagePedratap);

	imagePapel = al_load_bitmap("papel.bmp");
	imageXPapel = al_get_bitmap_height(imagePapel);
	imageYPapel = al_get_bitmap_width(imagePapel);

	imagePapeltap = al_load_bitmap("papeltap.bmp");
	imageXPapeltap = al_get_bitmap_height(imagePapeltap);
	imageYPapeltap = al_get_bitmap_width(imagePapeltap);


	//criar fonte
	ALLEGRO_FONT* font40 = al_load_font("arial.ttf", 40, NULL);
	ALLEGRO_FONT* font12 = al_load_font("arial.ttf", 12, NULL);
	ALLEGRO_FONT* font20 = al_load_font("arial.ttf", 20, NULL);
	trilha = al_load_sample("click.ogg");
	inst_trilha = al_create_sample_instance(trilha);
	al_attach_sample_instance_to_mixer(inst_trilha,al_get_default_mixer());


	if (font40 == NULL) {
		fprintf(stderr, "font file does not exist or cannot be acessed!\n");
	}

	//criar fila
	fila_eventos = al_create_event_queue();

	//registro de eventos
	al_register_event_source(fila_eventos, al_get_keyboard_event_source());
	al_register_event_source(fila_eventos, al_get_display_event_source(Janela));
	al_register_event_source(fila_eventos, al_get_mouse_event_source());
	al_register_event_source(fila_eventos, al_get_timer_event_source(timer));



//----------loop principal------------
	al_clear_to_color(al_map_rgb(6, 155, 214));
	srand(time(NULL));
	al_start_timer(timer);
	while (!fim)
	{
		ALLEGRO_EVENT ev;
		
		al_wait_for_event(fila_eventos, &ev);

		//-------------- eventos e logica ----------------
		
		

		if (ev.type == ALLEGRO_EVENT_KEY_DOWN)//down eh pra quando pressiona
		{
			if (ev.keyboard.keycode == ALLEGRO_KEY_ESCAPE)
			{
				fprintf(file, "%i", score);
				fim = true;
			}
		}
		else if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
			fprintf(file, "%i", score);
			fim = true;
		}

		if (ev.type == ALLEGRO_EVENT_MOUSE_AXES)
		{
			posx = ev.mouse.x;
			posy = ev.mouse.y;

		}

		if (tela == 0)
		{
			al_draw_textf(font40, al_map_rgb(0, 0, 0), largura/2, 100, ALLEGRO_ALIGN_CENTRE, "JOKENPO");
			al_draw_textf(font12, al_map_rgb(0, 0, 0), largura / 2, 140, ALLEGRO_ALIGN_CENTRE, "by Augusto Mota");
			
			
			if (posx> (largura / 2) - 100 && posx< (largura / 2) + 100 && posy>(altura / 2) - 50 && posy <
				(altura / 2) + 50)
			{
				al_draw_filled_rounded_rectangle((largura / 2) - 100, (altura / 2) - 50,
					(largura / 2) + 100, (altura / 2) + 50, 10, 10, al_map_rgb(46, 189, 176));
				al_draw_rounded_rectangle((largura / 2) - 100, (altura / 2) - 50,
					(largura / 2) + 100, (altura / 2) + 50, 10, 10, al_map_rgb(28, 115, 107), 4);
				al_draw_textf(font20, al_map_rgb(0, 0, 0), largura / 2, (altura / 2) - 15, ALLEGRO_ALIGN_CENTRE, "INICIAR");

				if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN)
				{
					if (ev.mouse.button & 1)
					{
						al_play_sample_instance(inst_trilha);
						al_clear_to_color(al_map_rgb(6, 155, 214));
						tela++;
					}
				}
			}
			else {
			al_draw_filled_rounded_rectangle((largura / 2) - 100, (altura / 2) - 50,
				(largura / 2) + 100, (altura / 2) + 50, 10, 10, al_map_rgb(60,247,230));
			al_draw_rounded_rectangle((largura / 2) - 100, (altura / 2) - 50,
				(largura / 2) + 100, (altura / 2) + 50, 10, 10, al_map_rgb(28, 115, 107),4);
			al_draw_textf(font20, al_map_rgb(0, 0, 0), largura / 2, (altura / 2) - 15, ALLEGRO_ALIGN_CENTRE, "INICIAR");

			}
			


		}
		else if (tela==1)
		{
			


			al_draw_textf(font20, al_map_rgb(0, 0, 0), 45, 40, ALLEGRO_ALIGN_CENTRE, "CPU: %d",pontos_cpu);
			al_draw_textf(font20, al_map_rgb(0, 0, 0), 50, 60, ALLEGRO_ALIGN_CENTRE, "USER: %d", pontos_jogador);
			al_draw_textf(font40, al_map_rgb(0, 0, 0), largura / 2, 100, ALLEGRO_ALIGN_CENTRE, "SCORE: %d",score);

			if (posx > 112 && posx< 247 && posy>600 && posy <730)
			{
				al_draw_bitmap(imagePedratap, (largura / 2) - 290, (altura / 2) + 130, 0);
				if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN)
				{
					if (ev.mouse.button & 1)
					{
						al_play_sample_instance(inst_trilha);
						al_clear_to_color(al_map_rgb(6, 155, 214));
						jokenpo(PEDRA);

					}
				}
				
			}
			else if (posx > 310 && posx < 508 && posy>600 && posy < 730)
			{
				al_draw_bitmap(imagePapeltap, (largura / 2) - 90, (altura / 2) + 150, 0);
				if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN)
				{
					if (ev.mouse.button & 1)
					{
						al_play_sample_instance(inst_trilha);
						al_clear_to_color(al_map_rgb(6, 155, 214));
						jokenpo(PAPEL);
					}
				}
			}
			else if (posx > 580 && posx < 673 && posy>600 && posy < 730)
			{
				al_draw_bitmap(imageTesouratap, (largura / 2) + 160, (altura / 2) + 130, 0);
				if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN)
				{
					if (ev.mouse.button & 1)
					{
						al_play_sample_instance(inst_trilha);
						al_clear_to_color(al_map_rgb(6, 155, 214));
						jokenpo(TESOURA);
					}
				}
			}
			else if (posx > 700 && posx < 790 && posy>15 && posy < 53)
			{
				al_draw_filled_rounded_rectangle(largura - 100, 10,
					largura - 10, 50, 10, 10, al_map_rgb(46, 189, 176));
				al_draw_rounded_rectangle(largura - 100, 10,
					largura - 10, 50, 10, 10, al_map_rgb(28, 115, 107), 4);
				al_draw_textf(font20, al_map_rgb(0, 0, 0), largura - 55, 17, ALLEGRO_ALIGN_CENTRE, "RESET");
				if (ev.mouse.button & 1)
				{
					al_play_sample_instance(inst_trilha);
					al_clear_to_color(al_map_rgb(6, 155, 214));
					score = 0;
					pontos_cpu = 0;
					pontos_jogador = 0;
				}
			}
			else {
				al_draw_bitmap(imageTesoura, (largura / 2) + 160, (altura / 2) + 130, 0);
				al_draw_bitmap(imagePapel, (largura / 2) - 90, (altura / 2) + 150, 0);
				al_draw_bitmap(imagePedra, (largura / 2) - 290, (altura / 2) + 130, 0);
				al_draw_filled_rounded_rectangle(largura - 100, 10,
					largura - 10, 50, 10, 10, al_map_rgb(60, 247, 230));
				al_draw_rounded_rectangle(largura - 100, 10,
					largura - 10, 50, 10, 10, al_map_rgb(28, 115, 107), 4);
				al_draw_textf(font20, al_map_rgb(0, 0, 0), largura - 55, 17, ALLEGRO_ALIGN_CENTRE, "RESET");
			}
			

		}


		al_flip_display();
	}














	//destruicao
	al_destroy_display(Janela);
	al_destroy_bitmap(imageTesoura);
	al_destroy_font(font40);
	al_destroy_event_queue(fila_eventos);
	al_destroy_timer(timer);
	fclose(file);
	return 0;
}
