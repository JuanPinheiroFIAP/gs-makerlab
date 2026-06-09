$fn = 60;

// --- Dimensões SG90 ---
servo_x = 23;
servo_y = 12.5;
servo_z = 22.5;

// --- Dimensões Arduino Uno ---
ard_x = 69;
ard_y = 53;
ard_z = 2;   

// --- Dimensões bateria 9V ---
bat_x = 48;
bat_y = 26;
bat_z = 17;

// BASE ESPACIAL
module base_espacial() {
    difference() {
        union() {
            // corpo hexagonal principal
            cylinder(h=35, r=35, $fn=6);
            // 3 pés radiais com furos de fixação
            for (a = [0, 120, 240])
                rotate([0, 0, a])
                translate([35, 0, 0])
                hull() {
                    cylinder(h=5, r=5);
                    translate([10, 0, 0]) cylinder(h=5, r=3);
                }
        }
    }
}


// ELO VERTICAL
module elo_vertical() {
    difference() {
        union() {
            // corpo oco
            cube([30, 30, 100]);
            // pino de articulação no topo
            translate([15, 15, 100])
                cylinder(h=8, d=12);
        }
        // interior oco (alivia peso)
        translate([5, 5, 5])
            cube([20, 20, 90]);
        // encaixe Servo 2 no topo (controlado por D9)
        translate([(30 - servo_x)/2, (30 - servo_y)/2, 100 - servo_z + 2])
            cube([servo_x, servo_y, servo_z]);
    }
}

// ELO HORIZONTAL
module elo_horizontal() {
    difference() {
        cube([120, 30, 20]);
        // interior oco
        translate([5, 5, -1])
            cube([110, 20, 22]);
    }
    translate([120, 15, 10])
    rotate([0, 90, 0])
        cylinder(h=10, d=12);
}

// DEDO DA GARRA
module dedo() {
    hull() {
        cube([40, 10, 8]);
        translate([50, 2, 0])
            cube([2, 6, 8]);
    }
}

// GARRA ESPACIAL
module garra() {
    difference() {
        cube([35, 25, 30]);
        // encaixe Servo 3 (controlado por D10)
        translate([5, 6, 3])
            cube([servo_x, servo_y, servo_z]);
    }
    // dedo superior (+20°)
    translate([35, 15, 18])
    rotate([0, 0, 20])
        dedo();
    // dedo inferior (-20°)
    translate([35, 10, 10])
    rotate([0, 0, -20])
    mirror([0, 1, 0])
        dedo();
}


// PAINEL SOLAR
module painel() {
    difference() {
        cube([40, 2, 25]);
        // grade de células solares
        for (col = [0:4])
            for (row = [0:3])
                translate([2 + col*8, -0.1, 2 + row*6])
                    cube([6, 2.2, 4]);
    }
}

// MONTAGEM COMPLETA
// ------ 1. BASE ESPACIAL (azul) ------
color("#4a8fd4")
base_espacial();

// ------ 2. ELO VERTICAL (verde) ------
//    Senta no topo da base z=35, centralizado em XY
color("#4cad5a")
translate([-15, -15, 35])
elo_vertical();

// ------ 3. ELO HORIZONTAL (laranja) ------
color("#e8a020")
translate([-15, -15, 125])
elo_horizontal();

// ------ 4. GARRA (vermelho) ------
color("#d43f3a")
translate([115, -12, 120])
garra();

// ------ 5. PAINÉIS SOLARES ×2 (azul royal) ------
//    Saem pelas laterais Y da base (r=35)
color("#1560a8")
translate([-20, 35, 5])
painel();

color("#1560a8")
translate([-20, -37, 5])
painel();

// OPCIONAL — isolar peça individual
// base_espacial();
// suporte_eletronica();
// elo_vertical();
// elo_horizontal();
// garra();
// painel();
// dedo();
// arduino_uno();
// lm7805();
// bateria_9v();
// led_status();
// resistor_1k();
