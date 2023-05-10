Module.onRuntimeInitialized = () => {
    window.addEventListener('load', start);
}

var g;
var canvas = document.getElementById('mycanvas');

var random = document.getElementById('random');
var undo = document.getElementById('undo');
var redo = document.getElementById('redo');
var solve = document.getElementById('solve');
var restart = document.getElementById('restart');
// load  image
var grille = new Image();
grille.src = "empty2.png";
var immutable_zero = new Image();
immutable_zero.src = "immu_zero.png";
var immutable_one = new Image();
immutable_one.src = "immu_one.png";
var zero = new Image();
zero.src = "zero.png"
var one = new Image();
one.src = "one.jpg"
var win = new Image();
win.src = "gameover.png"


canvas.addEventListener('click',playMove);



function drawCanvas() {
    var ctx = canvas.getContext('2d');
    var width = canvas.width;
    var height = canvas.height;
    var nb_rows = Module._nb_rows(g);
    var nb_cols = Module._nb_cols(g);
    ctx.clearRect(0, 0, width, height);
    ctx.save();
    ctx.drawImage(grille, 0, 0, width, height);
    ctx.strokeStyle = "white";
    var win_x = 1, win_y = 1, win_w = 1, win_h = 1;
    if (nb_rows == 10) {
        win_x = 3, win_y = 3, win_w = 4, win_h = 3;
    }
    if (nb_rows == 8) {
        win_x = 2, win_y = 2, win_w = 4, win_h = 3;
    }
    if (nb_rows == 6) {
        win_x = 1, win_y = 1.5, win_w = 4, win_h = 3;
    }
    if (nb_rows == 4) {
        win_x = 1, win_y = 1.5, win_w = 2, win_h = 1;
    }
    if (nb_rows == 2) {
        win_x = 0, win_y = 0.5, win_w = 2, win_h = 1;
    }
    for (i = 0, x = 0; i < width && x < nb_rows; i += width / nb_rows, x++) {
        for (j = 0, y = 0; j < height && y < nb_cols; j += height / nb_cols, y++) {
            //Drawing the grill of the game
            ctx.strokeRect(i, j, width / nb_rows, height / nb_cols);
            //Put the zero or one in the square and print the game
            if (Module._get_number(g, x, y) == 1 && Module._is_immutable(g, x, y))
                ctx.drawImage(immutable_one, j, i, width / nb_rows, height / nb_cols);
            if (Module._get_number(g, x, y) == 1 && !(Module._is_immutable(g, x, y)))
                ctx.drawImage(one, j, i, width / nb_rows, height / nb_cols);
            if (Module._get_number(g, x, y) == 0 && Module._is_immutable(g, x, y))
                ctx.drawImage(immutable_zero, j, i, width / nb_rows, height / nb_cols);
            if (Module._get_number(g, x, y) == 0 && !(Module._is_immutable(g, x, y)))
                ctx.drawImage(zero, j, i, width / nb_rows, height / nb_cols);
            if (Module._has_error(g, x, y)) {
                // draw a red square if we have error in some square
                ctx.save();
                ctx.fillStyle = "rgba(255, 0, 0, .5)";
                ctx.fillRect(j, i, width / nb_rows, height / nb_cols);
                ctx.restore();
            }
            if (Module._is_over(g)) {
                ctx.drawImage(win, (width / nb_rows) * win_x, ((height / nb_cols) * win_y), ((width / nb_rows) * win_w), ((height / nb_cols) * win_h));
            }
        }
    }
    ctx.restore();
}


//RESTART
// Récupération du bouton "Restart"
var restartButton = document.getElementById("restart");
restartButton.addEventListener("click", function () {
    Module._restart(g);
    drawCanvas();
});
canvas.addEventListener('click', restart)
function restart(event){
    event.preventDefault();// prevent default context menu to appear...
    console.log("left click at position:", event.offsetX, event.offsetY);  
}

//UNDO
//Récupération du bouton "undo"
var undoButton = document.getElementById("undo");
undoButton.addEventListener("click", function () {
    Module._undo(g);
    drawCanvas();
});
canvas.addEventListener('click', undo)
function undo(event){
    event.preventDefault();// prevent default context menu to appear...
    console.log("left click at position:", event.offsetX, event.offsetY);  
}

//RANDOM
//Récupération du bouton "random"
var randomButton = document.getElementById("random");
randomButton.addEventListener("click", function () {
    g = Module._new_random(6,6,0,0);
    drawCanvas();
});
canvas.addEventListener('click', random)
function undo(event) {
    event.preventDefault();// prevent default context menu to appear...
    console.log("left click at position:", event.offsetX, event.offsetY);
}

//REDO
//Récupération du bouton "redo"
var redoButton = document.getElementById("redo");
redoButton.addEventListener("click", function () {
    Module._redo(g);
    drawCanvas();
});
canvas.addEventListener('click', redo)
function redo(event){
    event.preventDefault();// prevent default context menu to appear...
    console.log("left click at position:", event.offsetX, event.offsetY);  
}

//SOLVE
//Récupération du bouton "solve"
var solveButton = document.getElementById("solve");
solveButton.addEventListener("click", function () {
    Module._solve(g);
    drawCanvas();
});
canvas.addEventListener('click', solve)
function solve(event){
    event.preventDefault();// prevent default context menu to appear...
    console.log("left click at position:", event.offsetX, event.offsetY);  
}



function playMove(event) {
    event.preventDefault();// prevent default context menu to appear...
    // get relative cursor position in canvas
    console.log("left click at position:", event.offsetX, event.offsetY);
    var nb_rows = Module._nb_rows(g);
    var nb_cols = Module._nb_cols(g);
    var width = canvas.width;
    var height = canvas.height;

    for (x = 0, x_next = width / nb_rows, j = 0; x < width; x += width / nb_rows, x_next += width / nb_rows, j++) {
        for (y = 0, y_next = height / nb_cols, i = 0; y < height; y += height / nb_cols, y_next += height / nb_cols, i++) {
            /Modifies the square after a click/
            if ((x <= event.offsetX && event.offsetX <= x_next) && (y <= event.offsetY && event.offsetY <= y_next)) {
                if (Module._get_number(g, i, j) == 1 && !(Module._is_immutable(g, i, j))) {
                    Module._play_move(g, i, j, 0);
                } else if (Module._get_number(g, i, j) == 0 && !(Module._is_immutable(g, i, j))) {
                    Module._play_move(g, i, j, 2);
                } else {
                    Module._play_move(g, i, j, 1);
                }
            }
        }
    }
    drawCanvas();
}



function start() {
    console.log("call start routine");
    g = Module._new_default();
    drawCanvas();
}