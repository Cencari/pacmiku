  
# Pacmiku  

  ![](https://i.pinimg.com/736x/c0/34/68/c0346825af6a3c75453e5b79471c8607.jpg)

Este projeto é uma reimplementação do clássico jogo Pacman desenvolvido em C utilizando a biblioteca raylib. Ele foi criado como trabalho final para a disciplina de Programação de Computadores 2 na UFRJ. O tema central é um Vocaloid, com foco na personagem Hatsune Miku.  
  
## Funções implementadas:  
  
Abaixo, detalhamos as contribuições e funcionalidades que já estão prontas no projeto.  
  
### Caio:  
  
* Save do jogo:  
	* Documentação: Commit 62cb842  
	* Funcoes implementadas:
		* load_save_game(filename, save_data)  
		* unload_save_game(filename, save_data)  
		* update_save(filename, save_data, update)  
		* create_record(record, player_name)
    	* int retrive_data(save_data, player_name, record);
	* Estruturas implementadas:  
		* RECORD (record_data): Armazena estatísticas individuais do jogador (nome, contagem de jogos, vitórias, pontuação máxima e média).  
		* RECORD_NODE: Nó da lista duplamente encadeada contendo ponteiros para o dado (RECORD) e para os nós adjacentes.  
		* RECORD_LIST: Estrutura de controle da lista, mantendo referências para o início (head) e fim (tail).  
		* SAVE: Estrutura principal que agrupa a lista de registros e o contador total de elementos.  
* Load do mapa:  
	* Documentação: Commit c996d4e  
	* Funcoes implementadas:  
		* load_map(filename, buffer)  
		* unload_map(buffer)  
		* read_filename(filename)  
		* check_filename(filename)  
		* error_print(error_code)  
	* Macros implementadas:  
		* MAX_ROWS (20) / MAX_COLUMNS (40): Define as dimensões fixas esperadas para a matriz do mapa a ser carregada.  
		* EFILEFORM (144): Código de erro customizado para identificar formatação inválida dentro do arquivo de mapa.  
* Movimentação dos Ghosts:
	* Documentação: Commit d2b57ae  
	* Funcoes implementadas:  
		* decision(raw_actual_x, raw_actual_y, map, last_move, next_move)
	* Macros implementadas:  
		* RIGHT (0), DOWN (1), LEFT (2), UP (3): Constantes para as direções do movimento.
* Melhores pontuacoes:  
  	* Documentação: Commit e72b759  
  	* Funcoes implementadas:
		* int get_best_scores(save_data, rank_list, number_of_elements);  
	* Estruturas implementadas:  
		* SCORE_RANK_ELEM: Agrupamento de nome e pontuacao do jogador, get_best_scores preenche um vetor desses elementos.  
### Cláudio:  
  
* Movimentação e desenho do pacman
    * Funções implementadas:
        * void user_input(pacman* p, char** map);
        * void user_key(pacman* p, char** map);
        * void eat_pellet(pacman* p, char** map, int* score, int* total_pellets);             //desaparece com os pellets
        * //funções sobre textura
        * void draw_pacman(pacman *p);                           //desenha o pacman no mapa
        * void load_miku(pacman* p);                                       //faz o load da textura na gpu
        * void unload_miku(pacman* p);
* Drawing parcial das legendas
   * Funções implementadas:
        * void loadsprites(map_objects* obj);
        * void unloadsprites(map_objects* obj);

        * void count_pellets(char** map, int* total_pellets);

        * void draw_stationary(char** map, map_objects* obj);
        * void draw_score(int score);
        * void draw_caption(ghost* g, map_objects obj, Font vocaloid, int life);
        * void find_ini_pos(char** map, pacman* p, ghost* g);                 //encontra a posição inicial do pacman e fantasmas

## To-Do List:  
  
* Menu de pause durante o jogo  
* Menu  
* Sistema de adicionar pontuação  
* Sincronização dos frames de movimentação/logica de jogo e desenho
* Implementar o modo invulneravel (Tanto a fulga do fantasma, quanto a invunerabiidade de miku)
* Modificar save para suportar os niveis e o estado exato do jogo
* achar audios e musicas; Adicionar esses audios e musicas no jogo
* Revisar save_game.c (retrive_data)

### Se der tempo:  

* Revisar codigo para um padrão uniforme de desenvolvimento
* Retocar os sprintes
* fazer pixel art mais bonitinhas de vocaloids  
  
## Referencias  
  
* Voz: Vocaloid da Megami Studios, baixada no site dafont.  
