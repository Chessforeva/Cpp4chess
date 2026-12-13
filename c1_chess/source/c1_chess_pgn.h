// CHESS PGN class - to work with pgn-notated chess games
//  (analyses variants in comments, reads from .pgn file, outputs to html-file, boards to txt file)
//
// Designed on MS Studio C++
//
// Purpose:
//		1. Create a browsable web-page from pgn-file (optional sorting by rounds)
//		2. Create a txt-file of all boards and moves for chess games from pgn-file
//			(to see all information for positions processing) 
//
#ifndef _INC_C1_PGN_CHESS
#define _INC_C1_PGN_CHESS

#include "c1_chess.h"		// uses c1_chess class for chess logic

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

static char *c1_pgn_evPtr = "[Event \0",
	*c1_pgn_hdr_event = "Event \0", *c1_pgn_hdr_date = "Date \0",
	*c1_pgn_hdr_white = "White \0", *c1_pgn_hdr_black = "Black \0",
	*c1_pgn_hdr_round = "Round \0", *c1_pgn_hdr_site = "Site \0",
	*c1_pgn_hdr_result = "Result \0", *c1_pgn_hdr_FEN = "FEN \0";
static char *c1_pgn_p1s = "\\ ,.+=-/\0", *c1_pgn_ctwrd = " .,;)(}{][\0", *c1_pgn_Z0 = "Z0\0",
	*c1_pgn_p2stm = "  1:0 1-0 0:1 0-1 1/2-1/2 1/2:1/2 1/2 \0",
	*c1_pgn_mtry = "O0NBRQKabcdefgh\0", *c1_pgn_mtrpc = "NBRQK\0",
	*c1_pgn_mtr0 = "+#!?\0", *c1_pgn_mtr1 = "qrbn\0", *c1_pgn_mtr2 = "Xx-\0", *c1_pgn_ep = " (ep)",
	*c1_elim_br = "<br>\0", *c1_elim_nspc = "&nbsp;\0",
	*c1_elim_div0 = "<div\0", *c1_elim_div1 = "</div>\0"; 

static char *c1_domain_c = "https://chessforeva.gitlab.io/\0",
	*c1_scrBegin = "<script type=\"text/javascript\" \0", *c1_scrEnd = "</script>",
	*c1_htmcss0 = "<link rel=\"StyleSheet\" href=\"\0", *c1_htmcss1 = "c1_chess.css\" type=\"text/css\">\0";
char c1_domain[1024];

	/* Configuration values, assigned on object creation */
long c1_pgn_buffer_games_cnt = 200;
		/* maximum games to parse and sort for this object (about 1 megaevent to sort by rounds),
		200 is just fast without sorting */
long c1_pgn_filereader_buffer_size = 64 * 1024;	// 64Kb per-one-reading from file
// all other buffers grow as needed
long c1_pgn_file_size = 2 * 1024 * 1024;
		/* 2Mb is buffer in memory to compose the html result, txt file is not limited */


//--------Numeric Annotation Glyphs. Standard NAGs only
static const char *c1_pgn_ngWrds[]={
  "has", "Black", "White", "advantage", "the", "played", "control", "well",
   "placement", "very", "poorly", "moderate", "decisive", "slight", "good", "poor",
    "pawn", "time", "ending", "middlegame", "opening", "structure", "king", "move",
     "counterplay", "protected", "queenside", "kingside", "center", "deficit", "material",
      "for", "compensation", "(development)", "space", "Bishops", "pressure", "coordination",
       "piece", "queen", "rook", "bishop", "knight", "strong", "moderately", "weak", "placed",
        "rank", "first", "initiative", "position", "pawns", "color", "pair", "severe", "a5)",
         "(DR:x", "vulnerable", "(<<)", "(>>)", "(#)", "adequate", "than", "more", "(=/&)",
          "sufficient", "insufficient", "(->)", "attack", "lasting", "(^)", "(@)", "(O)",
		    "(zz)", "zugzwang", "resign)", "should", "crushing", "chances,", "equal"};

static const char *c1_pgn__ng[] = { "", "!", "?", "!!", "??", "speculative %17 (\"!?\")",
	"questionable %17 (\"?!\")","forced %17 (all others lose quickly)",
	"singular %17 (no reasonable alternatives)", "worst %17","drawish %32", "%4F %4E quiet %32 (=)",
	"%4F %4E active %32 (ECO ->/<-)", "unclear %32 (emerging &)","%2 %0 a %D %3 (+=)",
	"%1 %0 a %D %3 (=+)", "%2 %0 a %B %3 (+/-)", "%1 %0 a %B %3 (-/+)","%2 %0 a %C %3 (+-)",
	"%1 %0 a %C %3 (-+)", "%2 %0 a %4D %3 (%1 %4C %4B (+--)","%1 %0 a %4D %3 (%2 %4C %4B (--+)",
	"%2 is in %4A %49", "%1 is in %4A %49", "%2 %0 a %D %22 %3","%1 %0 a %D %22 %3",
	"%2 %0 a %B %22 %3 %48", "%1 %0 a %B %22 %3 %48", "%2 %0 a %C %22 %3","%1 %0 a %C %22 %3",
	"%2 %0 a %D %11 %21 %3", "%1 %0 a %D %11 %21 %3", "%2 %0 a %B %11 %21 %3 %47",
	"%1 %0 a %B %11 %21 %3 %47", "%2 %0 a %C %11 %21 %3", "%1 %0 a %C %11 %21 %3", "%2 %0 %4 %31 %46",
	"%1 %0 %4 %31 %46", "%2 %0 a %45 %31", "%1 %0 a %45 %31", "%2 %0 %4 %44 %43", "%1 %0 %4 %44 %43",
	"%2 %0 in%41 %20 %1F %1E %1D",
	"%1 %0 in%41 %20 %1F %1E %1D", "%2 %0 %41 %20 %1F %1E %1D %40","%1 %0 %41 %20 %1F %1E %1D %40",
	"%2 %0 %3F %3E %3D %20 %1F %1E %1D", "%1 %0 %3F %3E %3D %20 %1F %1E %1D","%2 %0 a %D %1C %6 %3",
	"%1 %0 a %D %1C %6 %3", "%2 %0 a %B %1C %6 %3 %3C", "%1 %0 a %B %1C %6 %3 %3C","%2 %0 a %C %1C %6 %3",
	"%1 %0 a %C %1C %6 %3", "%2 %0 a %D %1B %6 %3", "%1 %0 a %D %1B %6 %3","%2 %0 a %B %1B %6 %3 %3B",
	"%1 %0 a %B %1B %6 %3 %3B", "%2 %0 a %C %1B %6 %3", "%1 %0 a %C %1B %6 %3",
	"%2 %0 a %D %1A %6 %3", "%1 %0 a %D %1A %6 %3",
	"%2 %0 a %B %1A %6 %3 %3A", "%1 %0 a %B %1A %6 %3 %3A ","%2 %0 a %C %1A %6 %3", "%1 %0 a %C %1A %6 %3",
	"%2 %0 a %39 %30 %2F", "%1 %0 a %39 %30 %2F","%2 %0 a %7 %19 %30 %2F", "%1 %0 a %7 %19 %30 %2F",
	"%2 %0 a %A %19 %16", "%1 %0 a %A %19 %16","%2 %0 a %7 %19 %16", "%1 %0 a %7 %19 %16",
	"%2 %0 a %A %2E %16", "%1 %0 a %A %2E %16","%2 %0 a %7 %2E %16", "%1 %0 a %7 %2E %16",
	"%2 %0 a %9 %2D %10 %15", "%1 %0 a %9 %2D %10 %15", "%2 %0 a %2C %2D %10 %15 %38 %37",
	"%1 %0 a %2C %2D %10 %15 %38 %37",
	"%2 %0 a %2C %2B %10 %15","%1 %0 a %2C %2B %10 %15", "%2 %0 a %9 %2B %10 %15",
	"%1 %0 a %9 %2B %10 %15", "%2 %0 %F %2A %8","%1 %0 %F %2A %8", "%2 %0 %E %2A %8", "%1 %0 %E %2A %8",
	"%2 %0 %F %29 %8", "%1 %0 %F %29 %8","%2 %0 %E %29 %8 (diagonal)", "%1 %0 %E %29 %8",
	"%2 %0 %F %28 %8", "%1 %0 %F %28 %8","%2 %0 %E %28 %8 (%2F <=> file ||)", "%1 %0 %E %28 %8",
	"%2 %0 %F %27 %8", "%1 %0 %F %27 %8", "%2 %0 %E %27 %8", "%1 %0 %E %27 %8", "%2 %0 %F %26 %25",
	"%1 %0 %F %26 %25", "%2 %0 %E %26 %25","%1 %0 %E %26 %25", "%2 %0 %5 %4 %14 %9 %A",
	"%1 %0 %5 %4 %14 %9 %A", "%2 %0 %5 %4 %14 %A","%1 %0 %5 %4 %14 %A", "%2 %0 %5 %4 %14 %7",
	"%1 %0 %5 %4 %14 %7", "%2 %0 %5 %4 %14 %9 %7","%1 %0 %5 %4 %14 %9 %7", "%2 %0 %5 %4 %13 %9 %A",
	"%1 %0 %5 %4 %13 %9 %A", "%2 %0 %5 %4 %13 %A","%1 %0 %5 %4 %13 %A", "%2 %0 %5 %4 %13 %7",
	"%1 %0 %5 %4 %13 %7", "%2 %0 %5 %4 %13 %9 %7","%1 %0 %5 %4 %13 %9 %7",
	"%2 %0 %5 %4 %12 %9 %A", "%1 %0 %5 %4 %12 %9 %A", "%2 %0 %5 %4 %12 %A","%1 %0 %5 %4 %12 %A",
	"%2 %0 %5 %4 %12 %7", "%1 %0 %5 %4 %12 %7", "%2 %0 %5 %4 %12 %9 %7","%1 %0 %5 %4 %12 %9 %7",
	"%2 %0 %D %18", "%1 %0 %D %18", "%2 %0 %B %18 (->/<-)", "%1 %0 %B %18","%2 %0 %C %18",	"%1 %0 %C %18",
	"%2 %0 %B %11 %6 %24", "%1 %0 %B %11 %6 %24", "%2 %0 %36 %11 %6 %24","%1 %0 %36 %11 %6 %24",
	"With %4 idea", "Aimed against", "Better %17", "Worse %17",
	"Equivalent %17","Editors Remark (\"RR\")", "Novelty (\"N\")", "Weak point", "Endgame", "Line",
	"Diagonal","%2 %0 a %35 of %23", "%1 %0 a %35 of %23", "%23 of opposite %34", "%23 of same %34",
	"","","","","","","","","","","","","","","","","","","","","","","","","",
	"","","","","","","","","","","Etc.", "Doubled %33", "Isolated %10",
	"Connected %33", "Hanging %33", "Backwards %10","","","","", "","Diagram (\"D\", \"#\")" };

	// helping function
int c1_getHx(char c) { return ( (c>='0' && c<='9') ? c-'0': ((c>='A' && c<='F') ? c-'A'+10 : -1 )); };

	// memory allocation with check
void *c1_alloc( void *p, size_t size )
	{
	void *q = realloc( p, size>0 ? size : 1 );
	if(q==NULL) { printf("\nOut of memory.\n"); exit(1); }
	return q;
	}

	// makes the buffer large enough for "need" elements
template <class T> void c1_grow( T *&p, size_t &cap, size_t need )
	{
	if(need<=cap) return;
	size_t n = (cap<1024 ? 1024 : cap);
	while(n<need) n<<=1;
	p = (T *)c1_alloc( p, n*sizeof(T) );
	cap = n;
	}


void c1_getNAGdescr(int nag, char *outp)		// puts description for nag to buffer
	{
		char *p, *w, c;
		int i=0, j=0, k, k2;
		if(nag>=0 && nag<=201)
			{
			p = (char *)c1_pgn__ng[nag];
			for(;;i++)
				{
				c=p[i];
				if(c=='%')		// decrypt whole word
					{
					c=p[++i]; k = c1_getHx(c);
					c=p[++i]; k2 = c1_getHx(c);
					if(k2>=0) k=(k<<4) + k2;
					else i--;
					w = (char *)c1_pgn_ngWrds[k];
					for(;;)
						{
						c=*(w++);
						if(c==0) break;
						outp[j++]=c;
						}
					}
				else
					{
					if(c==0) break;
					outp[j++]=c;
					}
				}
			}
		outp[j]=0;
	}

static const int c1_cnt_em = 18;
static char *c1_em[] = { "&nbsp;&nbsp;&nbsp;&nbsp;", "<br>", "0-0-0","1/2-1/2",")\">",
  "\"_pgn","_pOc(","</div>","onclick=","<div class=","\" id=\"_pI",
  " width=\"", "height=\"", "style=\"float:", "<canvas id=\"_pgn_D_", "></canvas>",
  "'", "@" };
static const int c1_ln_em[] = { 24, 4, 5, 7, 3, 5, 5, 6, 8, 11, 9, 8, 8, 13, 19, 10, 1, 1 };

void c1_encodedata( char *data, char *wrkbuf ) {     /* encode compressed html */
	char c=1,*p,*w=wrkbuf;
	for(p=data;c!=0;p++)
		{
		c = (*p);
		for(int i=c1_cnt_em-1; i>=0; i--)
			{
			if( strncmp( p, c1_em[i], c1_ln_em[i] )==0 )
				{
				*(w++)='@';
				c = (i<10 ? '0' : 'a'-10) + i;
				p += (c1_ln_em[i]-1);
				break;
				}
			}
		if(c=='\\') c='/';		// backslash would break the javascript string
		*(w++)=c;
		}
	};

void c1_elimspaces( char *data ) {	/*remove spaces*/
	char c=1,*p,*w, *y, *z;
	int j,l,d,f;
	for(p=data;c!=0;p++)
		{
		c = (*p);
		if( strncmp( p, c1_elim_br, 4 )==0 )
			{
				y = &p[4];
				for(w=y; c!=0;)
					{
						c = (*w);
						if(c==' ') w++;
						else if( strncmp( w, c1_elim_nspc, 6 )==0 ) w+=6;
						else if( strncmp( w, c1_elim_br, 4 )==0 )
							{
							for(w+=4;c!=0;*(y++)=c) c = *(w++);
							break;
							}
						else break;
					}
			}

		for(j=0;j<2;j++)
			{
			z = (j==0 ? c1_elim_div0 : c1_elim_div1 );
			l = strlen(z);
			if( strncmp( p, z, l )==0 )
				{
				d = (j==0 ? 19 : 6);
				y = &p[d];
				for(c=1,w=y,f=0; c!=0;)
					{
						c = (*w);
						if(c==' ') { w++; f=1; }
						else if( strncmp( w, c1_elim_nspc, 6 )==0 ) { w+=6; f=1; }
						else if( strncmp( w, c1_elim_br, 4 )==0 ) { w+=4; f=1; }
						else if( strncmp( w, z, l )==0 )
							{
							if(f>0)
								for(;c!=0;*(y++)=c) c = *(w++);
							break;
							}
						else break;
					}
				}
			}
		}
	};

class c1_pgn {			// ------------------start of c1_pgn class

	public:
		int ns;				// starting move number
		char *startFEN;		// pointer to starting FEN

		struct Ttree {		/* structure - tree of moves in pgn data */
		int k;			// which move from the generated by k
		char uci[6];	// uci string of move, fxmp. "a2a1q\0"
		int N;			// current move number
		int sm;			// which side to move
		long pstruI;	// pointer to pstru

		// pointers of Ttree chain elements
		long T_sub;		// pointer to first element of sub-trees - next moves after this) (or 0)
		long T_next;	// pointer to next element of variation move in the same position (or 0)
		long T_pre;		// pointer to pre-element (opposite T_next)
		long T_up;		// pointer to parent (opposite T_sub)

		};	// pgn-tree for game

		Ttree *Tr;		// the main buffer for games
		long tc;		// usage of buffer
		size_t tcap;	// size of buffer

		struct Gstru {	/* structure of game data */
			long Ti;	// pointer to tree data (moves,variants)
			char *H;	// pointer to header data
			int rl;		// length of all header data
			char *pgn;	// pointer to pgn
			int sl;		// length of pgn data
			long idkN;	// object ID number for html
			int srnd;	// round data
			bool srtd;	// sorted flag
		};

		Gstru *G;		// Games list
		long gc;		// count of games
		long *Sort;		// array of sorted indexes
		bool fsort;		// can sort or not
			
		char *reader_buf;	// buffer for reading files

		int rf;			// result flags for ParsePgn function
						// 1 = to browsable html file
						// &2 = boards to text file (3-long notation only)

		bool ucdsymb;	// use unicode symbols (longer)

						// buffers where to compose
		char *Bhtm, *Bht2, *Btbl, *Benc;
		size_t hcap, pcap2, bcap, ecap;		// their sizes

		long *Ob;		// IDs for the window.onload call
		long oc;		// count of them
		size_t ocap;

		char *be;		// current end-pointer for this buffer
		char *ptbe;		// where to write _pgn_Pt datas
		char *tbbe;		// for board outputs

		int dist;		// distance for board table in html
		int canvCnt;	// count of canvas elements already
		int canvSize;	// size of canvas element
		bool tabs;		// should add tabs or not
		bool tooLarge;	// if too large result
		long bLength;	// length of html-result

		struct Vstru {	/* structure of variant data */
			char c;		// '{' or '('
			int i;		// position
			long Tv;	// current tree position
			int N;		// current move number
			int sm;		// which side to move
			int f;		// numb-flag 
		};

		Vstru *Vr;		// list of current variants being processed
		int vc;			// count of current variants
		size_t vcap;

		struct Pstru {		/* structure of points for mouse clicks */
			long idk;		// object ID number for html
			char uci[6];	// uci string of move, fxmp. "a2a1q\0"
			char FEN[100];	// fen string
			int curmv;		// moves cntr.
			int v,vf;		// kinda flags for autoplay mode
		};

		Pstru *Pt;		// points to enter in browsing
		int pc;			// count of current point
		long pc_total;	// total for file
		size_t ptcap;

		int rnDk;		// random number simply avoid html-bugs

	/* growing of output buffers, keeps the pointers valid */
	void needHtml( size_t n, char **mark ) {
		size_t off = be - Bhtm, moff = (mark!=NULL ? *mark - Bhtm : 0);
		c1_grow( Bhtm, hcap, off+n );
		be = Bhtm + off;
		if(mark!=NULL) *mark = Bhtm + moff;
	};
	void needTxt( size_t n ) {
		size_t off = tbbe - Btbl;
		c1_grow( Btbl, bcap, off+n );
		tbbe = Btbl + off;
	};
	void needPt( size_t n ) {
		size_t off = ptbe - Bht2;
		c1_grow( Bht2, pcap2, off+n );
		ptbe = Bht2 + off;
	};

		/*Some tree functions*/
	long AddEmptySubTreeArray( long addto ) {
		c1_grow( Tr, tcap, tc+1 );
		Ttree *t = &Tr[tc];
		(*t).k = (*t).N = (*t).sm = 0;
		(*t).uci[0] = 0;
		(*t).T_sub = (*t).T_next = (*t).T_pre = NULL;
		(*t).pstruI = 0;
		(*t).T_up = addto;
		if(addto!=0) Tr[addto].T_sub = tc;
		return (tc++);
	};

	long GoLastElementTreeArray( long curr ) {
		long i = curr, n;
		for(;i!=0;)
			{
			n = Tr[i].T_next;
			Ttree t = Tr[i];
			if(n==0) break;
			i = n;
			}
		return i;
	};

	bool IsEmptyTreeArray( long curr ) {
		return (Tr[curr].T_next == Tr[curr].T_pre);	//==0
	};


	long AddElementToTreeArray( long addto ) {
		c1_grow( Tr, tcap, tc+1 );
		long i = GoLastElementTreeArray(addto);
		Tr[i].T_next = tc;
		Ttree *t = &Tr[tc];
		(*t).T_sub = (*t).T_up = (*t).T_next = 0;
		(*t).T_pre = i;
		return (tc++);
	};

	/* for single game very simple usage */
	void fromhist( c1_chess B ) {      /* generates tree from history */

	int r=0;
	if(gc>=c1_pgn_buffer_games_cnt) return;
	G[gc].H = NULL; G[gc].pgn = NULL;
	c1_chess B2;
	B2.setFEN( B.sFEN0[0]!=0 ? B.sFEN0 : c1_chess_sFEN );
	long j = AddEmptySubTreeArray(0);
	G[gc].Ti = j;
	Ttree *t = &Tr[j];
    for(int n=0; r>=0 && n<B.mc; n++)
		{
		c1_chess::hlist *h = &B.hist[n];
		B2.moveGen();
		r=-1;
		for(int k=0;r<0 && k<B2.gc;k++)
			{
			c1_chess::glist *o = &B2.genml[k];
			if((*o).f==(*h).m.f && (*o).t==(*h).m.t && ((*h).m.p==0 || (*o).p==(*h).m.p)) r=k;
			}
		if(r>=0)
			{
			j = AddElementToTreeArray(j);
			t = &Tr[j];
			(*t).k = r;
			B2.m2uci( h, (*t).uci );
			(*t).N = B2.moveNr();
			(*t).sm = B2.sm;
			(*t).pstruI = 0;
			B2.mkmove(r);
			}
		}
	gc++; 
    };

	void uciMoves( char *s, int gameNr ) {       /*tree to uci move list */
    
	int k=0,i=0;
	int gNr = gameNr;
	s[0]=0;
	long j = G[gNr].Ti;
	Ttree *t = &Tr[j];
    for(j = (*t).T_next; j!=0;j = (*t).T_next)
		{
		t = &Tr[j];
		if(k>0) s[i++]=' '; k=1;
		strcpy(&s[i], (*t).uci);
		i+=strlen(&s[i]);
		}
    };

	void cutword( char *s, char *wrd ) {	// current word, max. 255 chars
		int n=0;
		for(;n<255 && s[n]!=0 && strchr(c1_pgn_ctwrd,s[n])==NULL; n++) wrd[n]=s[n];
		wrd[n]=0;
	};

	void setPosAndMove( c1_chess *bo, Ttree To ) {  /* set FEN & move */
		if(To.sm==0)
			{
			(*bo).setFEN( startFEN );
			}
		else
			{
			(*bo).setFEN( Pt[ To.pstruI ].FEN );
			int k = (*bo).uci2I( To.uci );
			if(k>=0) (*bo).mkmove( k );
			}
        (*bo).moveGen();
    };

    void someSpaces ( char *s ) {		// this adds tab-spaces

		char *p = s;
		sprintf(p,"<br>"); p+=strlen(p);
		for(int l=0;l<vc && l<40;l++)
			{
			sprintf(p,"&nbsp;&nbsp;&nbsp;&nbsp;"); p+=strlen(p);
			}
    };

	/*in chess board*/ 
	bool c_is18( char c ) { return ( c>='1' && c<='8' ); }
	bool c_isAH( char c ) { return ( c>='a' && c<='h' ); }
	char c_toUpper( char c ) { return ( (c<'a') ? c : c-'a'+'A' ); }

	int moveTry(c1_chess &B, char *mv) {      /* mv=notated move, tries to move */
    
	char c=mv[0];
	int ln = strlen(mv);
    if(ln<2 || ln>=20) return -1;
    else if(strchr(c1_pgn_mtry,c)==NULL) return -1;

	char s[20],qf[2],qt[2],*z;
    int r=-1,j=0,k=0,f,w,y;
	bool cont;

	c1_chess::glist *o;

    for(;;)
		{
		c=mv[j++];
		if(c=='O') s[k++]='0';
		else if (c=='e' && mv[j]=='p') j++;
		else s[k++]=c;
		if(c==0) break;
		}
	ln = strlen(s);

    if(s[0]=='0' && s[1]=='-' && s[2]=='0')
		{
		int side = ((s[3]=='-' && s[4]=='0') ? 2 : 1);	// also "O-O+" and "O-O#"
		for(k=0;k<B.gc;k++)
			if(B.genml[k].k==side) return k;
		return -1;   
		}

    for(k=0;r<0 && k<B.gc;k++)
        {
		o = &B.genml[k];

		B.i2sq( (*o).f, qf );
		B.i2sq( (*o).t, qt );
                        
        c= c_toUpper( (*o).z );
		f=0;

        if(c=='P')
			{
			if(strchr(c1_pgn_mtrpc,s[0])!=NULL) continue;
			}
		else
			{
			if(c!=s[0]) continue;
			f++;
			}

        for(cont=false,y=0,w=0; w<4 && f<ln; f++)
			{
			c=s[f];
			if(strchr(c1_pgn_mtr0,c)!=NULL) {/*skip*/}
			else if((*o).p!=0 && w>2 && (c=='=' || strchr(c1_pgn_mtr1,c)!=NULL )) w=4;
			else if(strchr(c1_pgn_mtr2,c)!=NULL) { if(w<2) w=2; }          
			else if(c_isAH(c) && w<3)
				{
				if(w==1) w++;
				if(w==0 && qt[0]==s[f] && qt[1]==s[f+1]) w=4;
				if(w==0) if(qf[0]!=c) { cont=true; break; }
				if(w==2) if(qt[0]!=c) { cont=true; break; }
				w++;          
				}
			else if(c_is18(c))
				{
				if(w==0 || w==2) w++;
				if(w==1) if(qf[1]!=c) { cont=true; break; }
				if(w==3) if(qt[1]!=c) { cont=true; break; }
				w++;                  
				}
			else { cont=true; break; }
			if(w>2) y=f;          
			}
		if(cont) continue; 
         
        if((*o).p!=0)
			{
			cont=true;
			z=strchr(s,'='); if(z!=NULL) y=(z-s)+1;
			for(j=y;;)
				{
				c = s[j++];
				if(c==0) break;
				c = c_toUpper(c);
				if(c==(*o).p) { cont=false; break; }
				}
			if(cont) continue;
			}       
        
		r=k;
		}
        
     return r;
     
    };

	void move2unicode(bool unicoded, char *mto, char *m, char c, int k) {       /* converts to unicode symbols */

	if(!unicoded) strcpy(mto,m);
    else
	 {
	  int i, j, a=c1_chess::indexOfchar(c1_chess_S,c);
	  sprintf(mto,"&#98%d;%s",11+a,
		  &m[ (k>0||((c=='P'||c=='p')&&m[1]!='x') ? 0 : 1 ) ]);
	  i=c1_chess::indexOfchar(mto,'=');
	  if(i>0)	// if promotion then convert promoted piece too
		{
		strcpy(&mto[35],&mto[i+2]);		// 35+...
		j=c1_chess::indexOfchar(c1_chess_S, mto[i+1] );
		sprintf(&mto[i+1],"&#98%d;%s",11+j+(a<7?0:6), &mto[35]);
		}
	
	 }
    };

	//=============================== PARSE PGN OF A GAME

	void ParsePgn_prepare( char *pgn ) {

	char c, *p, *wi=NULL, *z;

	for(p=pgn;;p++)			// convert TAB,CR,LF to ' '
		{
		c = *p;
		if(c==0) break;
		else if(c>0 && c<=13) *p = ' ';		// keep utf-8 characters
		}
	p=pgn;

	G[gc].srtd = false;

	int q=0,f=0;
	for(;;p++)
		{
		c=(*p);
		if(c==0) { p=pgn; break; }
		else if(c=='[')
			{
			if(f==0) { f=1; wi=p; }
			q++;
			}
		else if(c==']') q--;
		else if(q==0 && c!=' ') break;
		}

	size_t hl = ((f!=0 && p>wi) ? p-wi : 0);
	G[gc].H = (char *)c1_alloc( NULL, hl+1 );
	if(hl>0) memcpy( G[gc].H, wi, hl );
	G[gc].H[hl] = 0;

	G[gc].rl = strlen( G[gc].H );		// before we split the string
	char *p_round = getHeaderData( gc, c1_pgn_hdr_round, G[gc].rl );

	int rnd = c1_chess::toUInt(p_round);
	if(rnd>1000000) rnd=1000000;
	G[gc].srnd = rnd << 10;
	for(z=p_round;;)
		{
		c = *(z++);
		if(c==0) break;
		if(c=='.' || c==',')
			{
			int sub = c1_chess::toUInt(z);
			G[gc].srnd += (sub>1023 ? 1023 : sub);
			break;
			}
		}

	int ln = G[gc].sl = strlen(p);
	G[gc].pgn = (char *)c1_alloc( NULL, ln+1 );
	strcpy( G[gc].pgn, p );

	};


	void SortGamesByRounds() {	// sorting by rounds, before parsing chess logic
		long i,n=0,j=0;
		for(;n<gc; )
			{
			if(fsort)
				{
				int r = 0x7fffffff;
				for(i=0;i<gc;i++)
					{
					if(!G[i].srtd)
						{
						if(G[i].srnd<r) { j=i; r=G[i].srnd; }
						}
					}
				}
			else j=n;
			G[j].srtd = true;
			Sort[n++] = j;
			}
	};

	void ParsePgn( int gm )	{	// do the parsing

	Vstru *v1 = NULL;
	vc = 0;
	
	needHtml( 8192 + 4*(size_t)G[gm].rl + G[gm].sl, NULL );
	needTxt( 8192 + 4*(size_t)G[gm].rl );
	sprintf(be, "<tr><td>"); be+=strlen(be);

	canvCnt = 0;
	int slen = G[gm].sl;
	char c, *p = G[gm].pgn;
	char c_last = p[slen];
	p[slen] = 0;

	long j = AddEmptySubTreeArray(0);
	G[gm].Ti = j;

	char *be_0 = be;		// start of this game

	int q=0,f=0,Mn = 0,ff=1;
	bool vf = false;
	Ttree Tw;
	int i,u,w,k,nI, cId=0;
	int rl = G[gm].rl;
	char *p_event = getHeaderData( gm, c1_pgn_hdr_event, rl );
	char *p_date = getHeaderData( gm, c1_pgn_hdr_date, rl );
	char *p_white = getHeaderData( gm, c1_pgn_hdr_white, rl );
	char *p_black = getHeaderData( gm, c1_pgn_hdr_black, rl );
	char *p_round = getHeaderData( gm, c1_pgn_hdr_round, rl );
	char *p_site = getHeaderData( gm, c1_pgn_hdr_site, rl );
	char *p_result = getHeaderData( gm, c1_pgn_hdr_result, rl );
	char *p_FEN = getHeaderData( gm, c1_pgn_hdr_FEN, rl );

	if(strlen(p_white)>0)
		{
		sprintf(be,"<div class=\"_pgn_header\">%s %s ", p_white, p_result); be+=strlen(be);
		sprintf(be,"%s </div><div class=\"_pgn_header2\">(%s", p_black, p_date ); be+=strlen(be);
		sprintf(be,"%s %s%s %s", (strlen(p_event)>0 ? "," : "" ), p_event, (strlen(p_site)>0 ? "," : "" ), p_site);  be+=strlen(be);
		sprintf(be,"%s %s )</div><br>", (strlen(p_round)>0 ? ", round " : "" ), p_round);  be+=strlen(be);

		if((rf&2)>0)
			{
			sprintf(tbbe,"%s vs. %s (%s)\n", p_white, p_black, p_result); tbbe+=strlen(tbbe);
			sprintf(tbbe,"%s", p_date ); tbbe+=strlen(tbbe);
			sprintf(tbbe,"%s %s", (strlen(p_event)>0 ? "," : "" ), p_event); tbbe+=strlen(tbbe);
			sprintf(tbbe,"%s %s", (strlen(p_site)>0 ? "," : "" ), p_site);  tbbe+=strlen(tbbe);
			sprintf(tbbe,"%s %s\n", (strlen(p_round)>0 ? ", round " : "" ), p_round);  tbbe+=strlen(tbbe);
			}
		}

	c1_chess B2;
	startFEN = (strlen(p_FEN)>0 ? p_FEN : c1_chess_sFEN);
	B2.setFEN( startFEN );
	int start_sm = B2.sm;
	ns = 0;

	G[gm].idkN = rnDk + pc_total+pc;

	char tabspaces[2048], m[50], nags[512], fen[128];

	for(i=0;i<slen;i++, *(be)=0)
		{
		needHtml( 8192 + 64*(size_t)vc + slen, &be_0 );
		needTxt( 4096 + (size_t)slen );
		if((i & 0xf)==0)
			{
			cId = ((be-be_0)/dist);
			if((++cId)>canvCnt)
				{
				sprintf(be,"<canvas id=\"_pgn_D_%ld%d",G[gm].idkN,cId); be+=strlen(be);
				sprintf(be,"\" width=\"%d\" height=\"%d\" style=\"float:%s\"></canvas>",
					canvSize, canvSize, (cId&1 ? "left" : "right")); be+=strlen(be);
				canvCnt=cId;
				}
			}
		c = p[i];
		if(strchr(c1_pgn_p1s,c)!=NULL) { *(be++)=c; continue; }
		if(c=='<') { sprintf(be,"&lt;"); be+=strlen(be); continue; }
		if(c=='>') { sprintf(be,"&gt;"); be+=strlen(be); continue; }
		char t[256], th[260], tu[128];
		cutword( &p[i], t );
		int t1=strlen(t);
		sprintf(th," %s ",t);

		if(c=='$' && t1>1)
			{
				nI = c1_chess::toUInt(&p[i+1]);
				c1_getNAGdescr(nI,nags);
				if( strlen(nags) == 0 )
					{
					sprintf(be,"%s",t); be+=strlen(be);
					}
				else
					{
					sprintf(be,"<div class=\"_pgn_nag\">"); be+=strlen(be); 
					if(nI<5) sprintf(be,"<b>"); be+=strlen(be);
					for(q=0;q<strlen(nags);)
						{
						c = nags[q++];
						if(c=='<') sprintf(be,"&lt;");
						else if(c=='>') sprintf(be,"&gt;");
						else sprintf(be,"%c",c);
						be+=strlen(be);
						}
					if(nI<5) sprintf(be,"</b>"); be+=strlen(be);
					sprintf(be,"</div> "); be+=strlen(be); 
					}
				i+=(t1-1);    // skip
			}
		else if( (strcmp(t,c1_pgn_Z0)==0) || c=='%' || (t1>2 && strstr(c1_pgn_p2stm,th)!=NULL))
				{
				sprintf(be,"%s",t); be+=strlen(be);
				i+=(t1-1);    // skip
				}
		else
			{ 
     
			if(c=='{' || c=='(')
				{
				c1_grow( Vr, vcap, vc+1 );
				Vr[vc].c = c;		// new variant
				Vr[vc].i = i;
				Vr[vc].Tv = j;
				Vr[vc].N = Mn;
				Vr[vc].sm = B2.sm;
				Vr[vc].f = 0;
				vc++;

				if(tabs)
					{	someSpaces( tabspaces ); sprintf(be,"%s",tabspaces); be+=strlen(be); }

				sprintf(be,"<div class=\"_pgn%c\">",(c=='{' ? '2' : '3')); be+=strlen(be);
				if(!tabs) *(be++)=c;

				continue;  
				}

			if(vc>0)
				{
				v1 = &Vr[vc-1];   
				if(( (*v1).c=='(' && c==')') || ( (*v1).c=='{' && c=='}'))
					{

					j = (*v1).Tv;
					Tw = Tr[j];
					setPosAndMove( &B2, Tw );
					Mn=Tw.N;
					if(B2.sm>0) Mn++;
  
					vc--;        // end of last variant

					vf=true;

					if(!tabs) *(be++)=c;  
					sprintf(be,"</div>"); be+=strlen(be);
					if(tabs)
						{	someSpaces( tabspaces ); sprintf(be,"%s",tabspaces); be+=strlen(be); }

					continue; 
					}
				}

				if(c>'0' && c<='9')    // move number
					{
					char col = ' ';
					for(w=i+1;w<slen;w++)
						{
						c=p[w];
						if(!(c==' ' || (c>='0' && c<='9'))) break;
						}
					if(w<slen)
					{ 
					if(c=='.')
						{
						if(vc==0 || (*v1).f<3)
							{
							int Was_Mn = Mn, Was_sm = B2.sm;
							p[w]=0; Mn = c1_chess::toUInt(&p[i]); p[w]=c;

							if(vc==0 && ns==0) ns = Mn;   // number starts from
							if(vc>0 && (*v1).f<2)
								{
								if(p[w]=='.' && p[w+1]=='.') { if(B2.sm>0) B2.sm=-B2.sm; }
								else { if(B2.sm<0) B2.sm=-B2.sm; }
								if((*v1).f==0)
									{
									(*v1).N = Mn; (*v1).sm = B2.sm; (*v1).f=1;    // starting point for variant
									}
								if((Was_Mn==Mn && Was_sm>B2.sm) || (Was_Mn<Mn)) (*v1).f=3; //move point ahead
								long j_pre = j;
								for(u=vc-1;u>=0 && (*v1).f<2;u--)
									{
									v1 = &Vr[u];
									j = (*v1).Tv;
									if(!IsEmptyTreeArray(j))
										for(j = GoLastElementTreeArray(j); j!=0; )
											{
											Tw = Tr[j];
											if(Tw.sm==0) break;
											if((Tw.N==Mn-1 && Tw.sm<B2.sm) || (Tw.N==Mn && Tw.sm>B2.sm))
												{
												setPosAndMove( &B2, Tw );
												u=-99;
												break;
												}
											if(Tw.T_pre==0) break;
											j=Tw.T_pre;
											}
									}
									if(u>-99 && u<0)
										{
										if(Mn==ns && B2.sm==start_sm)	// variant of the very first move
											{
											B2.setFEN( startFEN );
											}
										j = j_pre;
										}      // don't know which move                                    
								}
							}
						col = ((p[w]=='.' && p[w+1]=='.') ? 'b' : 'w');
						for(;w<slen && p[w]=='.';w++); 
						} 
					}

					c = p[w]; p[w]=0;
					sprintf(be,"%s", &p[i]); be+=strlen(be);
					p[w] = c;

					i+=(w-i-1);
					}
				else
					{
					if(t1>0 && ns>0 && Mn>0 && (vc==0 || (*v1).f<3))
						{
														
							// analyse move       
						k=moveTry(B2, t);
     
						if(k>=0 && (vc==0 || (*v1).f>0 || t1>2))
							{
							if(vc>0 && (*v1).f<2)
								{
								j = AddEmptySubTreeArray(j);
								}
							j = AddElementToTreeArray(j);
							B2.I2long(k,m);
							B2.g2uci( &B2.genml[k], Tr[j].uci );
							B2.getFEN( fen );
							c1_grow( Pt, ptcap, pc+1 );
							strcpy( Pt[pc].FEN, fen );
							Tr[j].pstruI = pc;
							Tr[j].k = k;
							Tr[j].N = Mn;
							Tr[j].sm = B2.sm;
							Pt[pc].curmv = B2.mn0 + B2.mc;

							B2.mkmove(k);
							B2.moveGen();

							c1_chess::hlist *h = &B2.hist[B2.mc-1];
							if((*h).e>0) strcpy( &m[ strlen(m) ], c1_pgn_ep ); 

							if(vc==0)
							{
							 if(rf==2)
								{
								sprintf(tbbe,"%s\n\n",fen); tbbe+=strlen(tbbe);
								sprintf(tbbe,"%d%s%s\n", Mn, (B2.sm<0 ? "." : "..."), m); tbbe+=strlen(tbbe);
								B2.sPrintBoard( tbbe ); tbbe+=strlen(tbbe);
								}
							 if(rf==3)
								{
								if(ff>0)
									{
									if(strcmp(fen,c1_chess_sFEN)!=0)
										{
										sprintf(tbbe,"%s\n",fen); tbbe+=strlen(tbbe);
										B2.sPrintBoard( tbbe ); tbbe+=strlen(tbbe);
										}
									}
								if(B2.sm<0 || ff>0)
									{
									sprintf(tbbe,"%d%s", Mn, (B2.sm<0 ? "." : "..."));
									tbbe+=strlen(tbbe);
									}
								sprintf(tbbe,"%s ",m); tbbe+=strlen(tbbe);
								ff=0;
								}
							}

							if(B2.sm>0) Mn++;
							long pTp = rnDk + pc_total+pc;
							Pt[pc].idk = G[gm].idkN;

							move2unicode(ucdsymb, tu, t, (*h).m.z , (*h).m.k );

							sprintf(be,"<div class=\"_pgn1\" id=\"_pI%ld\" onclick=\"_pOc(%ld)\">%s</div>",
								pTp, pTp, tu ); be+=strlen(be);

							strcpy( Pt[pc].uci, Tr[j].uci );
							Pt[pc].v = vc; Pt[pc].vf = vf;
							pc++;
							if(vf>0) vf=0;
							if(vc>0 && (*v1).f<2) (*v1).f=2;
							}
						else
							{
							sprintf(be,"%s",t); be+=strlen(be);
							}       
        
						i+=(t1-1);       
						}
					else *(be++) = p[i];
					}
			}
		}

		p[slen] = c_last;

		int l2;
		if((rf&2)>0)
			{
			B2.getFEN( fen );
			needTxt( 1024 + strlen(p_result) );
			if(rf==2) sprintf(tbbe,"%s\n",fen); tbbe+=strlen(tbbe);
			sprintf(tbbe,"%s\n\n\n", p_result); tbbe+=strlen(tbbe);

			if(out!=NULL) fprintf(out,"%s", Btbl);		// simply flush txt file
			tbbe = Btbl;
			*(tbbe)=0;

			// this removes html datas, not needed
			l2 = 0;
			be=be_0;
			*(be)=0;
			}
		else
			{
			c1_elimspaces( be_0 );
			c1_grow( Benc, ecap, 2*strlen(be_0)+64 );
			c1_encodedata( be_0, Benc );
			be = be_0;
			*(be) = 0;
			needHtml( strlen(Benc)+256, &be_0 );
			sprintf(be_0,"%s>document.write(_c1_dcd('%s'));%s", c1_scrBegin, Benc,  c1_scrEnd);
			l2 = strlen(be_0);
			be=&be_0[l2];
			}

		bLength += l2;
		needHtml( 1024, NULL );
		sprintf(be, "</td></tr>"); be+=strlen(be);
		if( (bLength+1024)>c1_pgn_file_size ) tooLarge = true;

	};

	// get header data by game nr
	char *getHeaderData( int gm, char *tag, int l ) {
		char *p = G[gm].H, *pt=NULL, *q, *v;
		char c, t[30];
		int f=0,j;
		t[0]='[';

		strcpy(&t[1], tag);
		int w = strlen(t);
		for(j=0;j<l;j++,p++)
			if(strncmp(p, t,w)==0) break;
		pt = p;
		for(; j<l && f<2; p++,j++)
			{
			c=(*p);
			if(c=='"' || c==0)
				{
				if(f==0) { pt=p; pt++; }
				else if(f==1) (*p)=0;
				f++;
				}
			}
		for(q=pt; f>1; q++)	/* remove ? */
			{
			c=(*q);
			if(c==0) break;
			if(c=='?')
				{
				for(v=q;;)
					{
					c=*(++v);
					if(c!='?') *(q++)=c;
					if(c==0) break;
					}
				break;
				}
			}
		return pt;
	};


	FILE *in,*out;		// file handlers

	// parse all the collected games
	void ParseCollected() {
		long n;
		SortGamesByRounds();
		for(n=0; !tooLarge && n<gc; n++)
			{
			if((n & 0xf)==0) printf( ".");
			ParsePgn( fsort ? Sort[n] : n );
			}
	};

	// read and parse Pgn file (not limited in size)
	void ReadParsePgnFile( char *fname, char *to_fname ) {

		size_t rd, len=0, cap=0, i;
		int l,k,f;
		char *buf=NULL, *st, *at, *v, *p=NULL, c, *q;
		long count=0;
		bool eof=false, found=false;

		c1_0();
		pc_total = 0;

		// empty output
		be = Bhtm; (*be)=0;
		ptbe = Bht2; (*ptbe)=0;
		tbbe = Btbl; (*tbbe)=0;
		oc = 0;
		out = NULL;

		tooLarge = false;
		bLength = 0;

		needHtml( 8192 + strlen(to_fname) + 2*strlen(c1_domain), NULL );
		sprintf(be, "<!doctype html><head>"); be+=strlen(be);
		sprintf(be, "<meta http-equiv=Content-Type content=\"text/html; charset=utf-8\">"); be+=strlen(be);
		sprintf(be, "%s%s%s", c1_htmcss0, c1_domain, c1_htmcss1 ); be+=strlen(be);
		v = to_fname;		// sets title for the htm-file
		q = v;
		l = strlen(v);
		p = &v[l];
		for(k=l-1,f=0; k>=0; k--)
			{
			c = v[k];
			if(c=='/' || c=='\\') { q = &v[k+1]; break; }
			if(c=='.' && f==0) { p=&v[k]; f=1; }
			}
		sprintf(be, "<title>%.*s</title>", (int)(p-q), q); be+=strlen(be);	// do not modify the name

		sprintf(be, "</head><body>"); be+=strlen(be);
		sprintf(be, "%ssrc=\"%sc1_chess.js\">%s", c1_scrBegin, c1_domain, c1_scrEnd ); be+=strlen(be);
		sprintf(be, "<table>"); be+=strlen(be);

		needPt( 1024 );
		sprintf(ptbe,"%s> _pgn_Pt=[];_c1_Pt_add(\"",c1_scrBegin ); ptbe+=strlen(ptbe);

		in = fopen( fname, "rb" );
		if(in==NULL) { printf("Cannot open %s\n", fname); return; }
		if((rf&2)>0)
			{
			out = fopen( to_fname, "wb" );
			if(out==NULL) { printf("Cannot write %s\n", to_fname); fclose(in); return; }
			}

		while(!tooLarge && !eof)
			{
			c1_grow( buf, cap, len + c1_pgn_filereader_buffer_size + 1 );
			rd = fread( buf+len, 1, c1_pgn_filereader_buffer_size, in );
			eof = (rd < (size_t)c1_pgn_filereader_buffer_size);
			for(i=len; i<len+rd; i++)
				if(buf[i]==0) buf[i]=' ';		// replace 0th char, maybe unicode or mistake
			len += rd;
			buf[len]=0;

			st = strstr( buf, c1_pgn_evPtr );
			if(st==NULL)
				{
				if(!found && len>8)		// skip text before the first event
					{
					memmove( buf, buf+len-8, 9 );
					len = 8;
					}
				continue;
				}
			found = true;

			while(!tooLarge)
				{
				at = strstr( st+1, c1_pgn_evPtr );
				if(at==NULL && !eof) break;		// the game may continue
				if(at!=NULL) *(at)=0;
				ParsePgn_prepare(st); gc++;
				if(at!=NULL) *(at)='[';
				count++;
				if(gc>=c1_pgn_buffer_games_cnt)
					{
					fsort = false;	// don't sort, long file
					ParseCollected();
					ptbeAddMousePointers();
					pc_total += pc;
					c1_0();	// clear all
					printf( "%ld\n", count );
					}
				if(at==NULL) { st = buf+len; break; }
				st = at;
				}

			len -= (st-buf);		// keep the rest for the next reading
			memmove( buf, st, len+1 );
			}
		free(buf);

		ParseCollected();
		printf( "%ld\n", count );
		ptbeAddMousePointers();

		needPt( 4096 + 24*(size_t)oc );
		sprintf(ptbe,"i\");"); ptbe+=strlen(ptbe);

		char Q[30]; Q[0]=0;
		if(rnDk>0)
			{
			sprintf(Q,"%d",rnDk);
			sprintf(ptbe,"_c1_ML(%s);",Q); ptbe+=strlen(ptbe);
			}
		sprintf(ptbe,"function OnWinLd%s(){_c1_Pt_OnLd([",Q); ptbe+=strlen(ptbe);
		for(long n=oc-1;n>=0;n--)
			{
			sprintf(ptbe,"%ld%s", Ob[n], (n>0 ? "," : "")); ptbe+=strlen(ptbe);
			}
		sprintf(ptbe,"])}"); ptbe+=strlen(ptbe);
		sprintf(ptbe,"var oOnLd%s=window.onload;if(typeof(window.onload)==\"function\") ",Q); ptbe+=strlen(ptbe);
        sprintf(ptbe,"window.onload=function(){if(oOnLd%s) oOnLd%s();OnWinLd%s()};",Q,Q,Q); ptbe+=strlen(ptbe);
		sprintf(ptbe,"else window.onload=function(){OnWinLd%s()}%s",Q, c1_scrEnd ); ptbe+=strlen(ptbe);

		needHtml( strlen(Bht2) + 1024, NULL );
		sprintf(be, "</table>%s", Bht2); be+=strlen(be);
		sprintf(be, "</body></html>"); be+=strlen(be);

		if(tooLarge)
			{ sprintf(Bhtm, "<html><body>Result too large for %ldMb buffer. Increase /L=Mbytes option.</body></html>",
				c1_pgn_file_size>>20) ; }

		fclose(in);
		if((rf&2)==0)
			{
			out = fopen( to_fname, "wb" );
			if(out==NULL) printf("Cannot write %s\n", to_fname);
			else fprintf(out,"%s", Bhtm );
			}
		if(out!=NULL) fclose(out);
		out = NULL;
	};

	void ptbeAddMousePointers() {
		long k;
		int u=0;
		for(k=0;k<pc;k++)
			{
				Pstru *p = &Pt[k];
				int vf = (*p).vf;
				if(vf==0 && k>0)
					if(Pt[k-1].v<(*p).v) vf=1;

				needPt( 512 );
				sprintf(ptbe,"i%ldv%du%sz",(*p).idk, (*p).v, (*p).uci); ptbe+=strlen(ptbe);

				long pTp = rnDk + pc_total+k;
				if(pTp == (*p).idk)
					{
					c1_grow( Ob, ocap, oc+1 );
					Ob[oc++] = pTp;
					vf=1;
					}
				if(vf>0 || ((*p).curmv % 10 == 0))
					{
					if( strcmp( (*p).FEN, c1_chess_sFEN )==0 ) *(ptbe++)='0';
					else
						{
							char c, *q;
							for(q=(*p).FEN;;)
								{
									c = *(q++);
									if(c==0) break;
									if(c!='/') *(ptbe++)=c;
								}
						}
					}
			u++;
			if(u==50 && k+10<pc)
				{
					u=0;
					sprintf(ptbe,"i\");_c1_Pt_add(\""); ptbe+=strlen(ptbe);
				}
			*(ptbe)=0;
		}

	};

	void freeGames() {
		for(long n=0;n<gc;n++)
			{
			free(G[n].H); G[n].H=NULL;
			free(G[n].pgn); G[n].pgn=NULL;
			}
		gc = 0;
	};

	void c1_0() { 		// sets counters to 0
		freeGames();
		tc = 0; vc = 0; pc = 0; AddEmptySubTreeArray(0);
	};

	c1_pgn()
	{
		strcpy( c1_domain, c1_domain_c );	// main online domain
		rnDk = 0;

		/* --- remove these user option values when porting c_pgn class ---*/
		if(userGamesCnt>0) c1_pgn_buffer_games_cnt = userGamesCnt;
		if(userFileLimitSize>0) c1_pgn_file_size = userFileLimitSize;
		if(userNoDomainOption) c1_domain[0]=0;	// no domain
		if(userSafe4multiPosts)
			{
			srand( (unsigned)time(NULL) ^ (unsigned)clock() );
			rnDk = 1 + (int)((((long)rand()<<15) + rand()) % 999999);
			}
		/* ------- */


		// memory allocation
		G = (Gstru *) c1_alloc( NULL, sizeof(Gstru) * (c1_pgn_buffer_games_cnt+1));
		Sort = (long *) c1_alloc( NULL, sizeof(long) * (c1_pgn_buffer_games_cnt+1));
		Tr = NULL; Vr = NULL; Pt = NULL; Ob = NULL;
		Bhtm = NULL; Bht2 = NULL; Btbl = NULL; Benc = NULL;
		tcap = vcap = ptcap = ocap = hcap = pcap2 = bcap = ecap = 0;
		c1_grow( Tr, tcap, 1024 );
		c1_grow( Vr, vcap, 64 );
		c1_grow( Pt, ptcap, 1024 );
		c1_grow( Bhtm, hcap, 65536 );
		c1_grow( Bht2, pcap2, 65536 );
		c1_grow( Btbl, bcap, 65536 );
		c1_grow( Benc, ecap, 65536 );
		Bhtm[0]=0; Bht2[0]=0; Btbl[0]=0;
		be = Bhtm; ptbe = Bht2; tbbe = Btbl;
		in = NULL; out = NULL;
		gc = 0; oc = 0;
		c1_0();
		pc_total = 0;
		dist = 8000;	// canvas after each 8k characters 
		canvSize = 200;	// 200px
		tabs = false;
		
		fsort = false;
		rf = 1;			// default to html
		ucdsymb = false;
		tooLarge = false;
	};	// on object creation

	~c1_pgn()
	{
		freeGames();
		free(Pt);
		free(Ob);
		free(Bhtm);
		free(Bht2);
		free(Btbl);
		free(Benc);
		free(Vr);
		free(Tr);
		free(Sort);
		free(G);
	};	// on object deletion

};			// ------------------end of c1_pgn class

/*
void c1_pgn_samples() {

	// 1.single game functions
	c1_chess B;
	B.setFEN( c1_chess_sFEN );
	B.uciMoves( (char *)"e2e4 a7a6 e4e5 f7f5 e5f6");
	c1_pgn P1;
	P1.fromhist(B);			// to tree
	char ucimoves[6000];
	P1.uciMoves(ucimoves,0);	// from tree
	printf( "Uci moves:\n%s\n", ucimoves );

	// 2.parse files
	c1_pgn P;
	
	// make html file
	P.tabs = true;	// not inline
	P.ReadParsePgnFile("c:\\chess\\GarryKasparov\\Garry_Kasparov_1993_1994_pgn.txt", "OUTPUT.HTM");
	// and clear P object
	//P.c1_0();

	P.rf = 2;	// make a text file
	P.fsort = true;	// sort
	P.ReadParsePgnFile("c:\\chess\\GarryKasparov\\Garry_Kasparov_1993_1994_pgn.txt", "OUTPUT.TXT");

	if(P.tooLarge) printf( "Result too large.\n" );
	getchar();
};
*/

#endif  /* _INC_C1_PGN_CHESS */