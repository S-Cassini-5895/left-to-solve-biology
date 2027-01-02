"""Instrument the normal census to emit tied and empty-line representatives only."""
from pathlib import Path

code = Path(__file__).with_name("nine.cpp").read_text()

def insert(before, after):
    global code
    assert code.count(before) == 1
    code = code.replace(before, after)

insert("void run(int m){", """FILE *tieOut,*blankOut;
void run(int m){""")
insert("visit(makeBoard(A,B,m),stderr);", """
          if(flags!=1||br||bc){
             auto board=makeBoard(A,B,m);
             if(flags!=1)assert(fwrite(board.data(),sizeof(uint16_t),9,tieOut)==9);
             if(br||bc)assert(fwrite(board.data(),sizeof(uint16_t),9,blankOut)==9);
          }""")
insert("assert(argc==2&&", """assert(argc==4);
 tieOut=fopen(argv[2],"wb");blankOut=fopen(argv[3],"wb");
 assert(tieOut&&blankOut);
 assert(""")
insert("total.print();", """assert(!fclose(tieOut)&&!fclose(blankOut));
 total.print();""")
print(code)
