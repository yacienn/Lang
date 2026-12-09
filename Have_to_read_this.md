J'espère que vous liras ceci. J'ai remplacé les termes et phrases en français par leurs équivalents en anglais (notamment « Begin » et « End », et j'ai renommé la fonction « affichage » en « Write »). J'ai également modifié les déclarations de types pour passer des majuscules aux minuscules, car je préfère ainsi. 
(and i use only := not =)
Merci !

— Un code de test est disponible dans le dossier « test » ; vous pouvez l'utiliser.

Tout le code se trouve dans le dossier « src » ; il est organisé par fonctionnalités et j'y ai ajouté des commentaires pour en faciliter la lecture. 

to compile it use 
New-Item -ItemType Directory -Force build | Out-Null

win_bison -d -o build/parser.tab.c src/parser/parser.y
win_flex -o build/lex.yy.c src/lexer/lexer.l

gcc -Wall -Isrc/ast -Isrc/symbol -Isrc/operations -Isrc/expression -Isrc/declaration -Isrc/assignment -Isrc/condition -Isrc/loop -Isrc/semantic -Isrc/errors -Ibuild `
    build/parser.tab.c build/lex.yy.c `
    src/main/main.c src/ast/ast.c src/symbol/symbol.c src/operations/operations.c `
    src/expression/expression.c src/declaration/declaration.c src/assignment/assignment.c `
    src/condition/condition.c src/loop/loop.c src/semantic/semantic.c src/errors/errors.c `
    -o compiler.exe