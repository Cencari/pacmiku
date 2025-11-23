  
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
	* `SOON TO BE`
### Cláudio:  
  
* Movimentação e desenho do pacman  
* Drawing parcial das legendas  
   
## To-Do List:  
  
* Menu de pause durante o jogo  
* Menu  
* Implementar as funções do caio na main  
* botão do menu para escolher mapa  
* fazer pixel art mais bonitinhas de vocaloids  
* achar audios e musicas; Adicionar esses audios e musicas no jogo  
* embelezar todo esse lixo de jogo  
  
## Referencias  
  
* Voz: Vocaloid da Megami Studios, baixada no site dafont.  
