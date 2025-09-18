/*** Includes ***/
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>


/*** Defines ***/
#define CTRL_KEY(k) ((k)& 0x1f)

/*** Data ***/
struct termios original_termios;

/*** Terminal ***/
void die(const char *s)
{
	perror(s);
	exit(1);
}

void disableRawMode()
{
	if(tcsetattr(STDIN_FILENO,TCSAFLUSH,&original_termios)==-1){
		die("tcsetattr");		
	}
}


void enableRawMode()
{
	if(tcgetattr(STDIN_FILENO,&original_termios)==-1){die("tcgetattr");}
	atexit(disableRawMode);
	
	/* cria uma variavel do tipo termios (struct é para indicar 
	 * que é um data tipe custom, estudar esse
	 * topico depois).
	 */
	struct termios raw = original_termios;

	/* -Flags explanations:
	 * ECHO - Chama para o terminal não executar o comando echo que
	 * escrever as teclas digitadas pelo operado
	 *
	 * ICANON - Remete a flag do do modo Canon do teclado
	 *
	 * ISIG - desativa os comandos sigs do terminal (referece aos SIGINT
	 * e SIGTSTP) tal como ctrl+c e ctrl+z 
	 *  
	 * IXON and IXOFF - flags que remetem aos comando de controlle do 
	 * fluxo de informção pois ao se pressionar o ctrl+s o fluxo de
	 * dados irá cessar até ser executado um ctrl+q
	 *
	 * IEXTEN - referece a função do ctrl+v que nos terminais
	 * retornaria a forma literal de um comando
	 *
	 * ICRNL - serve como um tradutor de /r para /n, ver historia dos 
	 * teclados para entender, está merda provel ainda das typewriters
	 * o que iremos fazer é desativar essa flag pois não queremos nenhum
	 * tipo de converção ou tradução dos bytes
	 *
	 * OPOST - o uso mais comum desta flag é uma a tradução do \n para 
	 * \r\n
	 */

	/*
	 * Desativa a flag as flags de input listadas 
	 */
	raw.c_iflag  &= ~( BRKINT | ICRNL | INPCK | ISTRIP | IXON);


	/*
	 * Desativa as flags de output listadas
	 */
	raw.c_oflag &= ~(OPOST);

	/*
	 * This will set the character size para 8 bits per byte, normaly is standart but som
	 * sistems can be diferent.
	 */
	raw.c_cflag |= (CS8);
	/* 
	 * Desliga o as flags listadas do terminal (significado de cada flag
	 * acima se  não entender:favor de ir pesquisar.)
	*/
	raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG );
	
	raw.c_cc[VMIN] = 0;
	raw.c_cc[VTIME] = 1;

	/*
	 * da set nos attributos do terminal verificando o raw como
	 * referencia
	 */
	if(tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw)==-1){die("tcsetattr");}
}




char editorReadKey()
{
	// This method will wait for one key be presse and will return it
	int nread;
	char c;
	while ((nread = read(STDIN_FILENO, &c, 1))!=1)
	{
		if(nread == -1 && errno != EAGAIN)
		{
			die("read");
		}
	}
	return c;
}

/*** Output ***/
void editorRefreshScreen()
{
	write(STDOUT_FILENO, "\x1b[2J", 4);
}


/*** Input ***/
void editorProcessKeypress()
{
	char c = editorReadKey();
	switch(c)
	{
		case CTRL_KEY('q'):
		{
			exit(0);
			break;
		}
	}
}




/*** Init ***/
int main(void)
{
	
	enableRawMode();

	while(1)
	{
		editorRefreshScreen();
		editorProcessKeypress();		
	}
	return 0;
}
