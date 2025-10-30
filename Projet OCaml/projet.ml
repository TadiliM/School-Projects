let valid_chars = " !\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~" 
;;

(* zipper dont les éléments sont de type 'a et l'élément courrant de type 'b *)

type ('a,'b) zipper =
  { before:  'a list (* liste des éléments précédents dans l'ordre inversé *)
    ; current: 'b
    ; after:   'a list (* liste des éléments précédents dans l'ordre *)
    ; pos:     int (* position courrante *)
    }
;;

type cursor = Cursor;;

type line   = (char, cursor) zipper;;

type buffer = (line, line) zipper;;

type action =
    | Up
    | Left
    | Down
    | Right
    | Char of char
    | Newline
    | Delete
    | Backspace
;;

let empty_line = { before = []; current = Cursor; after = []; pos = 0 };;

let empty_buf  = { before = []; current = empty_line; after = []; pos = 0 };;

(** NE RIEN MODIFIER AVANT CE POINT **)

let sx = 800;; (* LARGEUR DE LA FENETRE GRAPHIQUE EN POINTS *)

let sy = 600;;  (* HAUTEUR DE LA FENETRE GRAPHIQUE EN POINTS *)


(* Je définie 3 ligne et 3 buffer pour effectuer des tests sur mes fonctions. 
   Je définie une ligne avec un curseur au milieu, un 2eme avec le curseur au début et un dernier avec le curseur à la fin
   De même pour les buffer avec la ligne courantes. *)

let ligne1 = { before = ['c'; 'b'; 'a']; current = Cursor; after = ['d'; 'e'; 'f'; 'g']; pos = 3 };;    (* représente : "abc | defg" avec le curseur entre le c et d *)
let ligne2 = { before = []; current = Cursor; after = ['a';'b';'c';'d';'e';'f';'g']; pos = 0 };;        (* représente : "| abcdefg" avec le curseur avant le a *)
let ligne3 = { before = ['g';'f';'e';'d';'c';'b';'a']; current = Cursor; after = []; pos = 7 };;        (* représente : "abcdefg| " avec le curseur après le g *)

let buf1 = { before = [ligne1]; current = ligne2 ; after = [ligne3]; pos = 1 };;                        (* représente : abcdefg
                                                                                                                        abcdefg   <----
                                                                                                                        abcdefg           *)
let buf2 = { before = []; current = ligne1 ; after = [ligne2; ligne3]; pos = 0 };;                      (* représente : abcdefg   <----
                                                                                                                        abcdefg
                                                                                                                        abcdefg           *)
let buf3 = { before = [ligne2; ligne1]; current = ligne3; after = []; pos = 2};;                         (* représente : abcdefg   <----
                                                                                                                        abcdefg
                                                                                                                        abcdefg   <----   *)


(********* I - Première Partie ************)


(* get_current : ('a , 'b ) zipper -> 'b 

@requires [z] doit être un zipper bien formé
@ensures renvoie la partie l'élément courant du zipper [z]
@raises rien

test :
  get_current empty_buf = empty_line
  get_current empty_line  = Cursor
  get_current ligne1 = Cursor
  get_current buf1 = ligne2
  get_current buf2 = ligne1
  get_current buf3 = ligne3
  
  *)
let get_current z = z.current;;

(* TEST : *)
get_current empty_buf = empty_line;;
get_current empty_line  = Cursor;;
get_current ligne1 = Cursor;;
get_current buf1 = ligne2;;
get_current buf2 = ligne1;;
get_current buf3 = ligne3;;



(* get_pos : ('a , 'b ) zipper -> int

@requires [z] doit être un zipper bien formé
@ensures renvoie la position du curseur du zipper [z] si [z] est une ligne, 
  ou la position de la ligne courante si [z] est un buffer
@raises rien

test : 
  get_pos empty_line = 0
  get_pos empty_buf = 0
  get_pos ligne1 = 3
  get_pos ligne2 = 0
  get_pos ligne3 = 7
  get_pos buf1 = 1
  get_pos buf2 = 0
  get_pos buf3 = 2

*)
let get_pos z = z.pos;;

(* TEST : *)
get_pos empty_line = 0;;
get_pos empty_buf = 0;;
get_pos ligne1 = 3;;
get_pos ligne2 = 0;;
get_pos ligne3 = 7;;
get_pos buf1 = 1;;
get_pos buf2 = 0;;
get_pos buf3 = 2;;



(* fold_zipper :  (’a -> ’c -> ’c) -> (’b -> ’c -> ’c) -> (’a,’b) zipper -> ’c -> ’c

@requires [f] et [g] prennent sont des fonctions d'arité 2, [z] est un zipper bien formé,
  [acc0] doit être du même type que le type d'arrivé de [f] et [g]
@ensures applique [f] à chaque élément de [z.before] (dans l'ordre inverse),
  puis [g] à l'élément courant [z.current], puis [f] à chaque élément de [z.after] (dans l'ordre),
  en accumulant le résultat à partir de [acc0]
@raises rien

algo :
  appliquer List.fold_right à z.before avec f,
  puis passer l'accumulateur à g pour appliquer g à z.current,
  puis passer l'accumulateur à f pour appliquer f à z.after avec List.fold_left

test :
  fold_zipper (fun x acc -> acc@[x]) (fun x acc -> acc) ligne1 [] = ['a';'b';'c';'d';'e';'f';'g']
  fold_zipper (fun x acc -> acc@[x]) (fun x acc -> acc) ligne2 [] = ['a';'b';'c';'d';'e';'f';'g']
  fold_zipper (fun x acc -> acc@[x]) (fun x acc -> acc@[x]) buf1 [] = [ligne1; ligne2; ligne3]
  fold_zipper (fun x acc -> acc@[x]) (fun x acc -> acc@[x]) buf2 [] = [ligne1; ligne2; ligne3]  
  
  fold_zipper (fun x acc -> acc^(String.make 1 x)) (fun x acc -> acc) ligne1 "" = "abcdefg"
  fold_zipper (fun x acc -> acc^(String.make 1 x)) (fun x acc -> acc) ligne2 "" = "abcdefg"
  fold_zipper (fun x acc -> acc^(String.make 1 x)) (fun x acc -> acc) ligne3 "" = "abcdefg"

*)
let fold_zipper f g z acc0 = 

  let acc1 = List.fold_right (fun acc x -> f acc x) z.before acc0 in
  
  let acc2 = g z.current acc1 in
  
  List.fold_left (fun x acc -> f acc x) acc2 z.after

;;

(* TEST : *)
fold_zipper (fun x acc -> acc@[x]) (fun x acc -> acc) ligne1 [] = ['a';'b';'c';'d';'e';'f';'g'];;
fold_zipper (fun x acc -> acc@[x]) (fun x acc -> acc) ligne2 [] = ['a';'b';'c';'d';'e';'f';'g'];;
fold_zipper (fun x acc -> acc@[x]) (fun x acc -> acc@[x]) buf1 [] = [ligne1; ligne2; ligne3];;
fold_zipper (fun x acc -> acc@[x]) (fun x acc -> acc@[x]) buf2 [] = [ligne1; ligne2; ligne3];;

fold_zipper (fun x acc -> acc^(String.make 1 x)) (fun x acc -> acc) ligne1 "" = "abcdefg";;
fold_zipper (fun x acc -> acc^(String.make 1 x)) (fun x acc -> acc) ligne2 "" = "abcdefg";;
fold_zipper (fun x acc -> acc^(String.make 1 x)) (fun x acc -> acc) ligne3 "" = "abcdefg";;



(* update_with :  (’b -> ’c) -> (’a,’b) zipper -> (’a,’c) zipper 

@requires [z] est un zipper bien formé, [f] est une fonction
@ensures applique la fonction [f] à l'élément courant [z.current] du zipper [z],
  et renvoie un nouveau zipper avec le même contexte mais l'élément courant modifié
@raises rien

test :
  update_with (fun x -> empty_line) buf1 = {before = ligne1; current = empty_line; after = ligne3; pos = 1;}
  update_with (fun x -> ligne1) buf1 = {before = [ligne1]; current = ligne1; after = [ligne3]; pos = 1;}

*)
let update_with f z = 
  {before = z.before; current = f z.current; after = z.after; pos = z.pos};;

(* TEST : *)
update_with (fun x -> empty_line) buf1 = {before = [ligne1]; current = empty_line; after = [ligne3]; pos = 1;};;
update_with (fun x -> ligne1) buf1 = {before = [ligne1]; current = ligne1; after = [ligne3]; pos = 1;};;





(******** II - Deuxième Partie *******)


(* move_left_line : line -> line

@requires [ligne] est une ligne bien formé 
@ensures déplace le curseur d'une position vers la gauche dans la ligne [ligne].
  Si le curseur est déjà au début, la ligne est inchangée
@raises rien

algo : 
  si ligne.before = [] : move_left_line ligne = ligne 
  si ligne.before = a::l : move_left_line ligne déplace 'a' sur ligne.after et assigne l à ligne.before puis décrémente ligne.pos

test :
  move_left_line ligne2 = ligne2
  move_left_line ligne1 = {before = ['b';'a']; current = Cursor; after = ['c';'d';'e';'f';'g'], pos = 2 }
  move_left_line ligne3 = {before = ['f';'e';'d';'c';'b';'a'], current = Cursor; after = ['g']; pos = 6 }
*)
let move_left_line ligne = 
    match ligne.before with 
    | [] -> ligne
    | a::l -> 
    {
      before = l;
      current = Cursor;
      after = a::ligne.after;
      pos = ligne.pos - 1
    }
;;

(* TEST : *)
move_left_line ligne2 = ligne2;;
move_left_line ligne1 = {before = ['b';'a']; current = Cursor; after = ['c';'d';'e';'f';'g']; pos = 2 };;
move_left_line ligne3 = {before = ['f';'e';'d';'c';'b';'a']; current = Cursor; after = ['g']; pos = 6 };;


(* move_left buf : buffer -> buffer 

@requires [buf] est un buffer bien formé
@ensures déplace le curseur d'une position vers la gauche dans la ligne courante du buffer [buf]
@raises rien

test :
  move_left buf1 = {before = [ligne1]; current = move_left_line ligne2; after = [ligne3]; pos = 1}
  move_left buf2 = {before = []; current = move_left_line ligne1; after = [ligne2; ligne3]; pos = 0}
  move_left buf2 = {before = [ligne1; ligne2]; current = move_left_line ligne3; after = []; pos = 2}
*)
let move_left buf =
  update_with move_left_line buf
  ;;

(* TEST : *)
move_left buf1 = buf1;; 
move_left buf2 = {before = []; current = move_left_line ligne1; after = [ligne2; ligne3]; pos = 0};;
move_left buf3 = {before = [ligne2; ligne1]; current = move_left_line ligne3; after = []; pos = 2};;


(* move_right_line : line -> line

@requires [ligne] est une ligne bien formé 
@ensures déplace le curseur d'une position vers la droite dans la ligne [ligne].
  Si le curseur est déjà à la fin, la ligne est inchangée
@raises rien

algo : 
  si ligne.after = [] : move_left_line ligne = ligne 
  si ligne.after = a::l : move_left_line ligne déplace 'a' sur ligne.before et assigne l à ligne.after puis incrémente ligne.pos

test :
  move_right_line ligne3 = ligne3
  move_right_line ligne1 = {before = ['d';'c';'b';'a']; current = Cursor; after = ['e';'f';'g'], pos = 4 }
  move_right_line ligne2 = {before = ['a'], current = Cursor; after = ['b';'c';'d';'e';'f';'g']; pos = 1 }
*)
let move_right_line ligne = 
  match ligne.after with 
  | [] -> ligne
  | a::l -> 
  {
    before = a::ligne.before;
    current = Cursor;
    after = l;
    pos = ligne.pos + 1
    }
    ;;
    
(* TEST : *)
move_right_line ligne3 = ligne3;;
move_right_line ligne1 = {before = ['d';'c';'b';'a']; current = Cursor; after = ['e';'f';'g']; pos = 4 };;
move_right_line ligne2 = {before = ['a']; current = Cursor; after = ['b';'c';'d';'e';'f';'g']; pos = 1 };;


(* move_right buf : buffer -> buffer 

@requires [buf] est un buffer bien formé
@ensures déplace le curseur d'une position vers la droite dans la ligne courante du buffer [buf]
@raises rien

test :
  move_right buf1 = {before = [ligne1]; current = move_right_line ligne2; after = [ligne3]; pos = 1}
  move_right buf2 = {before = []; current = move_right_line ligne1; after = [ligne2; ligne3]; pos = 0}
  move_right buf2 = {before = [ligne1; ligne2]; current = move_right_line ligne3; after = []; pos = 2}
*)
let move_right buf =
  update_with move_right_line buf
  ;;

(* TEST : *)
move_right buf1 = {before = [ligne1]; current = move_right_line ligne2; after = [ligne3]; pos = 1};;
move_right buf2 = {before = []; current = move_right_line ligne1; after = [ligne2; ligne3]; pos = 0};;
move_right buf3 = buf3;;


(*  move_up buf : buffer -> buffer 

@requires [buf] est un buffer bien formé
@ensures déplace la ligne courrante de [buf] vers la ligne précédente
@raises rien

algo :
  si buf.before = [] : move_up buf = buf
  si buf.before = a::l : move_up buf déplace buf.current à buf.after, puis 'a' à buf.current, et assigne l à buf.before

test :
  move_up buf1 = { before = []; current = ligne1; after = [ligne2;ligne3]; pos = 0 }
  move_up buf2 = buf2
  move_up buf3 = { before = [ligne1]; current = ligne2; after = [ligne3]; pos = 1 }
*)
let move_up    buf = 
  match buf.before with
  | [] -> buf
  | a::l -> {
    before = l;
    current = a;
    after = buf.current::buf.after;
    pos = buf.pos - 1;
    }
    ;;
    
(* TEST : *)
move_up buf1 = { before = []; current = ligne1; after = [ligne2;ligne3]; pos = 0 };;
move_up buf2 = buf2;;
move_up buf3 = { before = [ligne1]; current = ligne2; after = [ligne3]; pos = 1 };;

(* move_down buf : buffer -> buffer 

@requires [buf] est un buffer bien formé
@ensures déplace la ligne courrante de [buf] vers la ligne suivante
@raises rien

algo :
si buf.after = [] : move_up buf = buf
si buf.after = a::l : move_up buf déplace buf.current à buf.before, puis 'a' à buf.current, et assigne l à buf.after

test :
move_down buf1 = buf3
move_down buf2 = buf1
move_down buf3 = buf3
*)
let move_down  buf =
  match buf.after with
  | [] -> buf
  | a::l -> {
    before = buf.current::buf.before;
    current = a;
    after = l;
    pos = buf.pos + 1;
    }
    ;;

(* TEST : *)
move_down buf1 = buf3;;
move_down buf2 = buf1;;
move_down buf3 = buf3;;


(* insert_char_line : char -> line -> line

@requires La ligne [ligne] doit être bien formée.
@ensures Insère le caractère [ch] à la position du curseur dans [ligne].
@raises rien

algo :
  ligne.before devient ch::ligne.before , et ligne.pos incrémente de 1

test :
  insert_char_line 'x' ligne1 = { before = ['x';'c';'b';'a']; current = Cursor; after = ['d';'e';'f';'g']; pos = 4 }
  insert_char_line 'y' ligne2 = { before = ['y']; current = Cursor; after = ['a';'b';'c';'d';'e';'f';'g']; pos = 1 }
  insert_char_line 'z' ligne3 = { before = ['z';'g';'f';'e';'d';'c';'b';'a']; current = Cursor; after = []; pos = 8}
*)
let insert_char_line ch ligne =
  {
    before = ch::ligne.before;
    current = Cursor;
    after = ligne.after;
    pos = ligne.pos + 1;
  }
;;

(* TEST : *)
insert_char_line 'x' ligne1 = { before = ['x';'c';'b';'a']; current = Cursor; after = ['d';'e';'f';'g']; pos = 4 };;
insert_char_line 'y' ligne2 = { before = ['y']; current = Cursor; after = ['a';'b';'c';'d';'e';'f';'g']; pos = 1 };;
insert_char_line 'z' ligne3 = { before = ['z';'g';'f';'e';'d';'c';'b';'a']; current = Cursor; after = []; pos = 8};;


(* insert_char : char -> buffer -> buffer

@requires Le buffer [buf] doit être bien formé.
@ensures Insère le caractère [ch] à la position du curseur dans la ligne courante de [buf].
@raises rien

test :
  insert_char 'x' buf1 = {before = buf1.before; current = insert_char_line 'x' buf1.current; after = buf1.after; pos = buf1.pos }
  insert_char 'y' buf2 = {before = buf2.before; current = insert_char_line 'y' buf2.current; after = buf2.after; pos = buf2.pos }
  insert_char 'z' buf3 = {before = buf3.before; current = insert_char_line 'z' buf3.current; after = buf3.after; pos = buf3.pos }
*)
let insert_char ch buf = 
  update_with (insert_char_line ch) buf  
;;

(* TEST : *)
insert_char 'x' buf1 = {before = buf1.before; current = insert_char_line 'x' buf1.current; after = buf1.after; pos = buf1.pos };;
insert_char 'y' buf2 = {before = buf2.before; current = insert_char_line 'y' buf2.current; after = buf2.after; pos = buf2.pos };;
insert_char 'z' buf3 = {before = buf3.before; current = insert_char_line 'z' buf3.current; after = buf3.after; pos = buf3.pos };;


(* do_suppr_line : line -> line

@requires La ligne [ligne] doit être bien formée.
@ensures Supprime le caractère situé juste après le curseur, ou ne fait rien si aucun.
@raises rien

algo :
  si ligne.after = [] : do_suppr_line ligne = ligne
  si ligne.after = a::l : do_suppr_line ligne transforme ligne.after en l 

test :
  do_suppr_line ligne1 = { before = ['c';'b';'a']; current = Cursor; after = ['e';'f';'g']; pos = 3 }
  do_suppr_line ligne3 = ligne3
  do_suppr_line ligne2 = { before = []; current = Cursor; after = ['f';'e';'d';'c';'b';'a']; pos = 0}
*)
let do_suppr_line ligne = 
  match ligne.after with
  | [] -> ligne
  | a::l ->
  {
    before = ligne.before;
    current = Cursor;
    after = l;
    pos = ligne.pos;
  }
;;

(* TEST : *)
do_suppr_line ligne1 = { before = ['c';'b';'a']; current = Cursor; after = ['e';'f';'g']; pos = 3 };;
do_suppr_line ligne3 = ligne3;;
do_suppr_line ligne2 = { before = []; current = Cursor; after = ['b'; 'c'; 'd'; 'e'; 'f'; 'g' ]; pos = 0};;



(* do_suppr : buffer -> buffer

@requires Le buffer [buf] doit être bien formé.
@ensures Supprime le caractère situé juste après le curseur dans la ligne courante de [buf].
@raises rien

test :
  do_suppr buf1 = { before = buf1.before; current = do_suppr_line buf1.current; after = buf1.after; pos = buf1.pos}
  do_suppr buf2 = { before = buf2.before; current = do_suppr_line buf2.current; after = buf2.after; pos = buf2.pos}
  do_suppr buf3 = { before = buf3.before; current = do_suppr_line buf3.current; after = buf3.after; pos = buf3.pos}
*)
  let do_suppr       buf = 
    update_with do_suppr_line buf
    ;;

(* TEST : *)
do_suppr buf1 = { before = buf1.before; current = do_suppr_line buf1.current; after = buf1.after; pos = buf1.pos};;
do_suppr buf2 = { before = buf2.before; current = do_suppr_line buf2.current; after = buf2.after; pos = buf2.pos};;
do_suppr buf3 = buf3;;


(* do_backspace_line : line -> line

@requires La ligne [ligne] doit être bien formée.
@ensures Supprime le caractère situé juste avant le curseur, ou ne fait rien si aucun.
@raises rien

algo :
  si ligne.before = [] : do_backspace_line line = line
  si ligne.before = a::l : do_backspace line assigne l à ligne.before

test :
  do_backspace_line ligne1 = { before = ['b';'a']; current = Cursor; after = ['d';'e';'f';'g']; pos = 2 }
  do_backspace_line ligne2 = ligne2
  do_backspace_line ligne3 = { before = ['f';'e';'d';'c';'b';'a']; current = Cursor; after = []; pos = 6} 
*)
let do_backspace_line ligne =
  match ligne.before with
  | [] -> ligne
  | a::l -> 
  {
    before = l;
    current = Cursor;
    after = ligne.after;
    pos = ligne.pos - 1;
  }
;;

(* TEST : *)
do_backspace_line ligne1 = { before = ['b';'a']; current = Cursor; after = ['d';'e';'f';'g']; pos = 2 };;
do_backspace_line ligne2 = ligne2;;
do_backspace_line ligne3 = { before = ['f';'e';'d';'c';'b';'a']; current = Cursor; after = []; pos = 6};; 


(* do_backspace : buffer -> buffer

@requires Le buffer [buf] doit être bien formé.
@ensures Supprime le caractère situé juste avant le curseur dans la ligne courante de [buf].
@raises rien

test :
  do_backspace buf1 = { before = buf1.before; current = do_backspace_line buf1.current; after = buf1.after; pos = buf1.pos }
  do_backspace buf2 = { before = buf2.before; current = do_backspace_line buf2.current; after = buf2.after; pos = buf2.pos }
  do_backspace buf3 = { before = buf3.before; current = do_backspace_line buf3.current; after = buf3.after; pos = buf3.pos }
*)
let do_backspace   buf = 
  update_with do_backspace_line buf
;;

(* TEST : *)
do_backspace buf1 = buf1;;
do_backspace buf2 = { before = buf2.before; current = do_backspace_line buf2.current; after = buf2.after; pos = buf2.pos };;
do_backspace buf3 = { before = buf3.before; current = do_backspace_line buf3.current; after = buf3.after; pos = buf3.pos };;


(* create_newline : buffer -> buffer

@requires Le buffer [buf] doit être bien formé.
@ensures Insère une nouvelle ligne vide à la position du curseur, la ligne courante devient vide.
@raises rien

test :
create_newline buf1 = { before = buf1.current::buf1.before; current = empty_line; after = buf1.after; pos = buf1.pos + 1}
create_newline buf2 = { before = buf2.current::buf2.before; current = empty_line; after = buf2.after; pos = buf2.pos + 1}
create_newline buf3 = { before = buf3.current::buf3.before; current = empty_line; after = buf3.after; pos = buf3.pos + 1}
*)
let create_newline buf = 
  {
    before = buf.current::buf.before;
    current = empty_line;
    after = buf.after;
    pos = buf.pos + 1;  
  }
;;

(* TEST : *)
create_newline buf1 = { before = buf1.current::buf1.before; current = empty_line; after = buf1.after; pos = buf1.pos + 1};;
create_newline buf2 = { before = buf2.current::buf2.before; current = empty_line; after = buf2.after; pos = buf2.pos + 1};;
create_newline buf3 = { before = buf3.current::buf3.before; current = empty_line; after = buf3.after; pos = buf3.pos + 1};;




(*****   III - Amélioration de l'implémentation des fonctions   ******)


(* Je définie une fonction permettant de déplacer le curseur d'une ligne à un certain endroit donné en argument *)

(* move_pos : int -> line -> line 

@requires [line] est une ligne bien formé, [n] est un entier positif
@ensures déplace le curseur de [line] à la position [n] 
@raises rien

test :
  move_pos 0 ligne1 = ligne2
  move_pos 3 ligne2 = ligne1
  move_pos 7 ligne1 = ligne3  
*)
let rec move_pos n line = 
  if n <> line.pos && n <= (List.length line.before) + (List.length line.after) && n >= 0 then
    if n < line.pos then
      move_pos n (move_left_line line) 
    else 
      move_pos n (move_right_line line)
  else 
    line
;;

(* TEST : *)
move_pos 0 ligne1 = ligne2;;
move_pos 3 ligne2 = ligne1;;
move_pos 7 ligne1 = ligne3;;


(* Fonction permettant d'obtenir la taille d'une ligne *)

(* taille : line -> int

@requires [line] est une ligne bien formé
@ensures renvoie la taille de [line]
@raises rien

test :
  taille ligne1 = 7
*)
let taille line =
  List.length line.before + List.length line.after;;

(* TEST : *)
taille ligne1 = 7;;

(*  move_up buf : buffer -> buffer 

@requires [buf] est un buffer bien formé
@ensures déplace la ligne courrante de [buf] vers la ligne précédente
@raises rien

algo :
  si buf.before = [] : move_up buf = buf
  si buf.before = a::l : move_up buf déplace buf.current à buf.after, puis 'a' à buf.current, et assigne l à buf.before

test :
  move_up buf1 = { before = []; current = move_pos (ligne2.pos) ligne1; after = [ligne2;ligne3]; pos = 0 }
move_up buf2 = { before = []; current = move_pos 0 ligne1; after = [ligne2; ligne3]; pos = 0}
move_up buf3 = { before = [ligne1]; current = move_pos (ligne3.pos) ligne2; after = [ligne3]; pos = 1 }
*)
let move_up buf =
  match buf.before with
  | [] -> update_with (move_pos 0) buf
  | a::l -> let position = get_pos buf.current in
    {
      before = l;
      current = move_pos position a;
      after = buf.current::buf.after;
      pos = buf.pos - 1
    }
;;

(* TEST : *)
move_up buf1 = { before = []; current = move_pos (ligne2.pos) ligne1; after = [ligne2;ligne3]; pos = 0 };;
move_up buf2 = { before = []; current = move_pos 0 ligne1; after = [ligne2; ligne3]; pos = 0};;
move_up buf3 = { before = [ligne1]; current = move_pos (ligne3.pos) ligne2; after = [ligne3]; pos = 1 };;


(* move_left buf : buffer -> buffer 

@requires [buf] est un buffer bien formé
@ensures déplace le curseur d'une position vers la gauche dans la ligne courante du buffer [buf]
@raises rien

test :
  move_left buf1 = { before = []; current = move_pos (taille ligne1) ligne1; after = [ligne2; ligne3]; pos = 0}
  move_left buf2 = {before = []; current = move_left_line ligne1; after = [ligne2; ligne3]; pos = 0}
  move_left buf3 = {before = [ligne2; ligne1]; current = move_left_line ligne3; after = []; pos = 2}
*)
let move_left buf =
  match buf.current.before with
  | [] ->                                              (* S'il n'y a plus de caractères précédents dans la ligne courante*)
  if buf.before <> [] then
    let buf1 = move_up buf in
    update_with (move_pos (taille buf1.current)) buf1  (* S'il exite encore une ligne précédente, on se déplace dessus avec la position de la ligne où on était*)
  else
    buf                                                (* Si il n'y a aucune ligne précédente, on ne fait rien car on est au début de l'éditeur de texte*)
  | _ -> update_with move_left_line buf                (* Si il y a encore des caractères précédents dans la ligne courante, on décale seulement le curseur à gauche *)
;;

(* TEST : *)
move_left buf1 = { before = []; current = move_pos (taille ligne1) ligne1; after = [ligne2; ligne3]; pos = 0};; 
move_left buf2 = {before = []; current = move_left_line ligne1; after = [ligne2; ligne3]; pos = 0};;
move_left buf3 = {before = [ligne2; ligne1]; current = move_left_line ligne3; after = []; pos = 2};;


(* move_down buf : buffer -> buffer 

@requires [buf] est un buffer bien formé
@ensures déplace la ligne courrante de [buf] vers la ligne suivante
@raises rien

algo :
si buf.after = [] : move_up buf = buf
si buf.after = a::l : move_up buf déplace buf.current à buf.before, puis 'a' à buf.current, et assigne l à buf.after

test :
move_down buf1 = { before = [ligne2; ligne1]; current = move_pos (ligne2.pos) ligne3; after = []; pos = 2}
move_down buf2 = { before = [ligne1]; current = move_pos (ligne1.pos) ligne2; after = [ligne3]; pos = 1}
move_down buf3 = buf3
*)
let move_down buf =
  match buf.after with
  | [] -> update_with (move_pos (taille buf.current)) buf
  | a::l -> let position = get_pos buf.current in
    {
      before = buf.current::buf.before;
      current = move_pos position a;
      after = l;
      pos = buf.pos + 1
    }
;;

(* TEST : *)
move_down buf1 = { before = [ligne2; ligne1]; current = move_pos (ligne2.pos) ligne3; after = []; pos = 2};;
move_down buf2 = { before = [ligne1]; current = move_pos (ligne1.pos) ligne2; after = [ligne3]; pos = 1};;
move_down buf3 = buf3;;


(* move_right buf : buffer -> buffer 

@requires [buf] est un buffer bien formé
@ensures déplace le curseur d'une position vers la droite dans la ligne courante du buffer [buf]
@raises rien

test :
  move_right buf1 = {before = [ligne1]; current = move_right_line ligne2; after = [ligne3]; pos = 1}
  move_right buf2 = {before = []; current = move_right_line ligne1; after = [ligne2; ligne3]; pos = 0}
  move_right buf2 = {before = [ligne1; ligne2]; current = move_right_line ligne3; after = []; pos = 2}
*)
let move_right buf =
  match buf.current.after with
  | [] ->                                     (* S'il n'y a plus de caractères suivants dans la ligne courante*)
  if buf.after <> [] then
    let buf = move_down buf in
    update_with (move_pos 0) buf              (* S'il exite encore une ligne précédente, on se déplace dessus avec la position de la ligne où on était*)
  else 
    buf                                       (* Si il n'y a aucune ligne suivante, on ne fait rien car on est à la fin de l'éditeur de texte*)
  | _ -> update_with move_right_line buf      (* Si il y a encore des caractères suivants dans la ligne courante, on décale seulement le curseur à droite *)
  
;;

(* TEST : *)
move_right buf1 = {before = [ligne1]; current = move_right_line ligne2; after = [ligne3]; pos = 1};;
move_right buf2 = {before = []; current = move_right_line ligne1; after = [ligne2; ligne3]; pos = 0};;
move_right buf3 = buf3;;

(* do_suppr : buffer -> buffer

@requires Le buffer [buf] doit être bien formé.
@ensures Supprime le caractère situé juste après le curseur dans la ligne courante de [buf].
@raises rien

test :
  do_suppr buf1 = { before = buf1.before; current = do_suppr_line buf1.current; after = buf1.after; pos = buf1.pos}
  do_suppr buf2 = { before = buf2.before; current = do_suppr_line buf2.current; after = buf2.after; pos = buf2.pos}
  do_suppr buf3 = { before = buf3.before; current = do_suppr_line buf3.current; after = buf3.after; pos = buf3.pos}
*)
let do_suppr buf =
  let ligne_courante = buf.current in
  match ligne_courante.after with
  | [] -> (
    match buf.after with
    | [] -> buf
    | a::l -> {
      before = buf.before;
      current = { 
        before = ligne_courante.before;
        current = Cursor;
        after = (move_pos 0 a).after;
        pos = ligne_courante.pos
      };
      after = l;
      pos = buf.pos;
    }
  )
  | _ -> update_with do_suppr_line buf
;;

(* TEST : *)
do_suppr buf1 = { before = buf1.before; current = do_suppr_line buf1.current; after = buf1.after; pos = buf1.pos};;
do_suppr buf2 = { before = buf2.before; current = do_suppr_line buf2.current; after = buf2.after; pos = buf2.pos};;
do_suppr buf3 = buf3;;


(* do_backspace : buffer -> buffer

@requires Le buffer [buf] doit être bien formé.
@ensures Supprime le caractère situé juste avant le curseur dans la ligne courante de [buf].
@raises rien

test :
  do_backspace buf1 = { before = []; current = { before = (move_pos (taille ligne1) ligne1).before; current = Cursor; after = ligne2.after; pos = taille ligne1}; after = [ligne3]; pos = 0 }
  do_backspace buf2 = { before = buf2.before; current = do_backspace_line buf2.current; after = buf2.after; pos = buf2.pos }
  do_backspace buf3 = { before = buf3.before; current = do_backspace_line buf3.current; after = buf3.after; pos = buf3.pos }
*)
let do_backspace buf =
  let ligne_courante = buf.current in
  match ligne_courante.before with
  | [] -> (
    match buf.before with
    | [] -> buf
    | a::l ->
    {
      before = l;
      current = { 
        before = (move_pos (taille a) a).before;
        current = Cursor;
        after = ligne_courante.after;
        pos = taille a;
      };
      after = buf.after;
      pos = buf.pos - 1;
    }
  )
  | _ -> update_with do_backspace_line buf
;;

(* TEST : *)
do_backspace buf1 = { before = []; current = { before = (move_pos (taille ligne1) ligne1).before; 
                                               current = Cursor; 
                                               after = ligne2.after; pos = taille ligne1}; 
                      after = [ligne3];  pos = 0 };;
do_backspace buf2 = { before = buf2.before; current = do_backspace_line buf2.current; after = buf2.after; pos = buf2.pos };;
do_backspace buf3 = { before = buf3.before; current = do_backspace_line buf3.current; after = buf3.after; pos = buf3.pos };;


(* create_newline : buffer -> buffer

@requires Le buffer [buf] doit être bien formé.
@ensures Insère une nouvelle ligne vide à la position du curseur, la ligne courante devient vide.
@raises rien

test :
create_newline buf1 = { before = buf1.current::buf1.before; current = empty_line; after = buf1.after; pos = buf1.pos + 1}
create_newline buf2 = { before = buf2.current::buf2.before; current = empty_line; after = buf2.after; pos = buf2.pos + 1}
create_newline buf3 = { before = buf3.current::buf3.before; current = empty_line; after = buf3.after; pos = buf3.pos + 1}
*)
let create_newline buf = 
  let ligne_courante = buf.current in
  let nouvelle_ligne = { before = []; current = Cursor; after = ligne_courante.after; pos = 0 } in
  let ligne_courante_coupee = { before = ligne_courante.before; current = Cursor; after = []; pos = ligne_courante.pos } in
  {
    before = ligne_courante_coupee :: buf.before;
    current = nouvelle_ligne;
    after = buf.after;
    pos = buf.pos + 1;
  }
;;

(* TEST : *)



(***** NE RIEN MODIFIER À PARTIR DE CE POINT **)       

let apply_action a buf =
    match a with
    | Up        -> move_up    buf
    | Left      -> move_left  buf
    | Down      -> move_down  buf
    | Right     -> move_right buf
    | Char ch   -> insert_char ch buf
    | Newline   -> create_newline buf
    | Delete    -> do_suppr buf
    | Backspace -> do_backspace buf
;;
let wopen () =
  let args = Printf.sprintf " %dx%d" sx sy in
  let _ = Graphics.open_graph args in
  let _ = Graphics.set_window_title "test" in
  ()

let font_width,font_height = 18,18

let line_height = font_height + 4

let line_width = font_width + 4
             
let default_char = Char.chr 167 



                 
let draw_square col row color c =
  let _ =
    Graphics.moveto (col*line_width+4) (Graphics.size_y () - row * line_height +2) in
  let _ = Graphics.set_color color in
  let _ = Graphics.fill_rect (col*(line_width)) (Graphics.size_y () - row * (line_width)) (line_width) (line_height) in
  let _ = Graphics.set_color Graphics.black in
  let _ = Graphics.draw_rect (col*(line_width)) (Graphics.size_y () - row * (line_width)) (line_width) (line_height)
  in
  Graphics.draw_char c



let draw_line is_current row l =
  let print i c =
    let _ = draw_square i row Graphics.white c in
    i+1
  in
  let col = List.fold_right (fun c i -> print i c) l.before 0 in
  let _ = List.fold_left print col l.after in 
  let _ =
    if is_current
    then
    let _ = Graphics.set_color Graphics.red in
      let _ = Graphics.fill_rect (col*(line_width)-2) (Graphics.size_y () - row * (line_width)) (4) (line_height) in
      Graphics.set_color Graphics.black
    else ()
  in
  ()

let draw_buffer buf =
  let print b j l =
    let _ = Format.printf "line : %d@." j in
    let _ = draw_line b j l in
    j+1
  in
  let row = List.fold_right (fun l j -> print false j l) buf.before 1 in
  let _ = print true row buf.current in
  List.fold_left (print false) (row+1) buf.after
  
  
let rec loop  buf =
  let _ = Graphics.clear_graph () in 
  let _ = draw_buffer buf in 
  let ev = Graphics.wait_next_event [Graphics.Key_pressed] in
  let ch = ev.Graphics.key in
  if Char.code ch = 27 (* esc *) 
  then ()
  else 
    let laction = [
        Char.chr 26,Up;
        Char.chr 19,Down;
        Char.chr 17,Left;
        Char.chr 4,Right;
        Char.chr 13,Newline;
        Char.chr 127,Delete;
        Char.chr 8,Backspace
      ]
    in
    let buf1 = 
      match List.assoc_opt ch laction with
      | Some a -> apply_action a buf
      | None ->
                  if String.contains valid_chars ch
         then apply_action  (Char ch) buf
         else
           let code = Char.code ch in
           let msg = if code >= 1 && code <= 26
                     then Format.sprintf " (CTRL + %c)" (Char.chr (Char.code 'A' + code -1 ))
                     else ""
           in
           let _ = 
             Format.fprintf Format.err_formatter
               "Invalid char : ascii code %d %s@."
               code
               msg
           in 
           buf
    in
    loop buf1
  
let main () =
  let _ = wopen () in
  let _ = loop empty_buf in 
  let _ = Graphics.close_graph () in
  ()

let _ = main  ()
