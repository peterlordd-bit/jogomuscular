#include <stdio.h>
#include <math.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>

const int LARGURA_TELA = 900;
const int ALTURA_TELA = 600;
const float PI = 3.1415926535;

const int SEGUNDOS_TURNO = 15;
const int TEMPO_TOTAL_JOGO = 30; // Totalizando 30 segundos exatos

struct Boneco {
    float x_base;
    float tempo_treino;
    int cliques;         // Registra a quantidade de ginástica por cliques
    bool ativo;
    float forca;
};

int main(int argc, char **argv) {
    // 1. Inicialização segura do núcleo e periféricos
    if (!al_init() || !al_init_primitives_addon() || !al_install_keyboard() || 
        !al_install_mouse() || !al_init_font_addon() || !al_init_ttf_addon()) {
        fprintf(stderr, "Erro ao carregar os componentes do Allegro.\n");
        return -1;
    }

    ALLEGRO_FONT *fonte = al_create_builtin_font();
    ALLEGRO_TIMER *timer = al_create_timer(1.0 / 60.0); // 60 FPS estável
    ALLEGRO_DISPLAY *display = al_create_display(LARGURA_TELA, ALTURA_TELA);
    ALLEGRO_EVENT_QUEUE *fila_eventos = al_create_event_queue();

    if (!fonte || !timer || !display || !fila_eventos) return -1;

    al_register_event_source(fila_eventos, al_get_display_event_source(display));
    al_register_event_source(fila_eventos, al_get_timer_event_source(timer));
    al_register_event_source(fila_eventos, al_get_keyboard_event_source());
    al_register_event_source(fila_eventos, al_get_mouse_event_source());

    // Configuração inicial dos atletas
    Boneco b1 = { 250.0, 0.0, 0, true,  4.0 };  // Começa ativo
    Boneco b2 = { 650.0, 0.0, 0, false, 4.0 };  // Começa inativo

    int frames_totais = 0;
    bool fim_de_jogo = false;
    bool executando = true;
    bool renderizar = true;

    al_start_timer(timer);

    // 2. Loop de Eventos do Jogo
    while (executando) {
        ALLEGRO_EVENT evento;
        al_wait_for_event(fila_eventos, &evento);

        // Atualização a cada Frame do Timer
        if (evento.type == ALLEGRO_EVENT_TIMER) {
            if (!fim_de_jogo) {
                frames_totais++;

                // Lógica de tempo linear rigorosa
                if (frames_totais < SEGUNDOS_TURNO * 60) {
                    // Turno do Jogador 1 (0 a 15 segundos)
                    b1.ativo = true;
                    b2.ativo = false;
                } 
                else if (frames_totais < TEMPO_TOTAL_JOGO * 60) {
                    // Turno do Jogador 2 (15 a 30 segundos)
                    b1.ativo = false;
                    b2.ativo = true;
                } 
                else {
                    // Fim de jogo definitivo (30 segundos atingidos)
                    fim_de_jogo = true;
                    b1.ativo = false;
                    b2.ativo = false;
                }

                // O braço retorna à posição inicial de descanso se não houver novos cliques
                if (b1.tempo_treino > 0) b1.tempo_treino -= 0.1;
                if (b2.tempo_treino > 0) b2.tempo_treino -= 0.1;

                // Modificador muscular direto: Cada clique adiciona espessura nas linhas físicas
                b1.forca = 4.0 + (b1.cliques * 0.4);
                b2.forca = 4.0 + (b2.cliques * 0.4);
            }
            renderizar = true;
        } 
        // Monitoramento de Entradas do Mouse
        else if (evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
            if (!fim_de_jogo) {
                // Ambos os jogadores agora usam estritamente o Botão Esquerdo (1)
                if (evento.mouse.button == 1) {
                    if (b1.ativo) {
                        b1.cliques++;
                        b1.tempo_treino = PI; // Joga o braço do Atleta 1 para cima
                    }
                    else if (b2.ativo) {
                        b2.cliques++;
                        b2.tempo_treino = PI; // Joga o braço do Atleta 2 para cima
                    }
                }
            }
        }
        else if (evento.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            executando = false;
        }
        else if (evento.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
                executando = false;
            }
        }

        // 3. Renderização de Gráficos e Interface
        if (renderizar && al_is_event_queue_empty(fila_eventos)) {
            renderizar = false;

            al_clear_to_color(al_map_rgb(20, 24, 30)); 
            al_draw_line(0, 480, LARGURA_TELA, 480, al_map_rgb(90, 100, 110), 6); 

            // Processamento de Cronômetro
            int segundos_atuais = frames_totais / 60;
            int contagem_turno = 0;

            if (segundos_atuais < 15) contagem_turno = 15 - segundos_atuais;
            else if (segundos_atuais < 30) contagem_turno = 30 - segundos_atuais;

            char painel_tempo[60], painel_acao[100], str_b1[50], str_b2[50];
            sprintf(painel_tempo, "TEMPO TOTAL DE ACADEMIA: %ds / 30s", segundos_atuais);
            sprintf(str_b1, "Cliques: %d (Musculo: %.1f)", b1.cliques, b1.forca);
            sprintf(str_b2, "Cliques: %d (Musculo: %.1f)", b2.cliques, b2.forca);

            if (!fim_de_jogo) {
                if (b1.ativo) sprintf(painel_acao, "TURNO DO ATLETA 1: CLIQUE ESQUERDO DO MOUSE! [%ds]", contagem_turno);
                else sprintf(painel_acao, "TURNO DO ATLETA 2: SUA VEZ! CLIQUE ESQUERDO DO MOUSE! [%ds]", contagem_turno);
            }

            al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, 20, ALLEGRO_ALIGN_CENTER, painel_tempo);
            if (!fim_de_jogo) {
                al_draw_text(fonte, al_map_rgb(46, 204, 113), LARGURA_TELA / 2, 45, ALLEGRO_ALIGN_CENTER, painel_acao);
            }

            // Exibição Gráfica Simultânea dos Dois Bonecos
            Boneco competidores[2] = { b1, b2 };
            for (int i = 0; i < 2; i++) {
                Boneco b = competidores[i];
                float cx = b.x_base;

                ALLEGRO_COLOR cor_corpo = al_map_rgb(110, 120, 130);
                if (b.ativo) {
                    cor_corpo = (i == 0) ? al_map_rgb(231, 76, 60) : al_map_rgb(52, 152, 219);
                }
                
                if (fim_de_jogo) {
                    if ((b1.cliques > b2.cliques && i == 0) || (b2.cliques > b1.cliques && i == 1)) {
                        cor_corpo = al_map_rgb(241, 196, 15); // O vencedor definitivo brilha em ouro
                    } else {
                        cor_corpo = al_map_rgb(60, 65, 70);   // O perdedor fica cinza escuro
                    }
                }

                al_draw_text(fonte, cor_corpo, cx, 120, ALLEGRO_ALIGN_CENTER, i == 0 ? "JOGADOR 1" : "JOGADOR 2");
                al_draw_text(fonte, al_map_rgb(230, 230, 230), cx, 140, ALLEGRO_ALIGN_CENTER, i == 0 ? str_b1 : str_b2);

                // Geometria estrutural do Stickman alimentado pela variável de força
                al_draw_circle(cx, 220, 25 + (b.forca * 0.2), cor_corpo, b.forca); 
                al_draw_line(cx, 245, cx, 360, cor_corpo, b.forca);                
                al_draw_line(cx, 360, cx - 40, 480, cor_corpo, b.forca);           
                al_draw_line(cx, 360, cx + 40, 480, cor_corpo, b.forca);           

                // Cinemática do braço com o peso
                float oscilacao = (sin(b.tempo_treino) + 1.0) / 2.0; 
                float ombro_x = cx, ombro_y = 260;
                float cotovelo_x = cx + 30 + (oscilacao * 10);
                float cotovelo_y = 310;
                float angulo = -10.0 - (oscilacao * 120.0);
                float rad = angulo * (PI / 180.0);
                float mao_x = cotovelo_x + cos(rad) * 60.0;
                float mao_y = cotovelo_y + sin(rad) * 60.0;

                al_draw_line(ombro_x, ombro_y, cotovelo_x, cotovelo_y, cor_corpo, b.forca);
                al_draw_line(cotovelo_x, cotovelo_y, mao_x, mao_y, cor_corpo, b.forca);

                // Halteres integrados que aumentam de escala com a força
                float dx_barra = cos(rad + PI / 2) * (25 + b.forca);
                float dy_barra = sin(rad + PI / 2) * (25 + b.forca);
                al_draw_line(mao_x - dx_barra, mao_y - dy_barra, mao_x + dx_barra, mao_y + dy_barra, al_map_rgb(190, 190, 190), b.forca + 2);
                al_draw_filled_circle(mao_x - dx_barra, mao_y - dy_barra, 12 + b.forca, al_map_rgb(45, 50, 55));
                al_draw_filled_circle(mao_x + dx_barra, mao_y + dy_barra, 12 + b.forca, al_map_rgb(45, 50, 55));
            }

            // Painel Suspenso de Vencedor
            if (fim_de_jogo) {
                al_draw_filled_rectangle(150, 230, 750, 370, al_map_rgba(0, 0, 0, 230));
                al_draw_rectangle(150, 230, 750, 370, al_map_rgb(241, 196, 15), 3);
                
                if (b1.cliques > b2.cliques) {
                    al_draw_text(fonte, al_map_rgb(241, 196, 15), LARGURA_TELA / 2, 280, ALLEGRO_ALIGN_CENTER, "FIM DO TREINO! JOGADOR 1 E O VENCEDOR MAIS MUSCULOSO!");
                } else if (b2.cliques > b1.cliques) {
                    al_draw_text(fonte, al_map_rgb(241, 196, 15), LARGURA_TELA / 2, 280, ALLEGRO_ALIGN_CENTER, "FIM DO TREINO! JOGADOR 2 E O VENCEDOR MAIS MUSCULOSO!");
                } else {
                    al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, 280, ALLEGRO_ALIGN_CENTER, "EMPATE! AMBOS TERMINARAM COM A MESMA QUANTIDADE DE MUSCULOS!");
                }
                al_draw_text(fonte, al_map_rgb(140, 140, 140), LARGURA_TELA / 2, 320, ALLEGRO_ALIGN_CENTER, "Pressione ESC para encerrar o programa.");
            }

            al_flip_display();
        }
    }

    // 4. Desalocação completa e fechamento limpo das chaves da main
    al_destroy_font(fonte);
    al_destroy_event_queue(fila_eventos);
    al_destroy_display(display);
    al_destroy_timer(timer);
    return 0;
}

