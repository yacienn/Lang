J'espère que tu liras ceci. J'ai remplacé les termes et phrases en français par leurs équivalents en anglais (notamment « Begin » et « End », et j'ai renommé la fonction « affichage » en « Write »). J'ai également modifié les déclarations de types pour passer des majuscules aux minuscules, car je préfère ainsi. Merci !


to compile it use 
mkdir build
win_bison -d -o build/parser.tab.c src/parser/parser.y
win_flex -o build/lex.yy.c src/lexer/lexer.l
gcc -Isrc/symbol -Isrc/operations -Isrc/expression -Isrc/declaration -Isrc/assignment -Isrc/condition -Ibuild build/parser.tab.c build/lex.yy.c src/main/main.c src/symbol/symbol.c src/operations/operations.c src/expression/expression.c src/declaration/declaration.c src/assignment/assignment.c src/condition/condition.c -o compiler.exe