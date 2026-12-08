// LineFollower plan A - chassis (parametrisch)
// Alle maten in mm. De maten zijn gekozen, niet gemeten op de echte onderdelen:
// controleer motor-, batterij- en sensormaten voordat je print.
// Assen: x = lengte (voor = +x), y = breedte, z = omhoog. De grond ligt op z = 0.
// Niet getest in OpenSCAD: exporteer per onderdeel en controleer de maat voor het printen.

// Welk onderdeel te tonen: assembly, chassis, motor_cradle, cell_holder, pcb_posts, sensor_bar, rear_panel, skid
part = "assembly"; // [assembly, chassis, motor_cradle, cell_holder, pcb_posts, sensor_bar, rear_panel, skid]

/* [Chassis] */
chassis_l = 120;        // lengte (x)
chassis_w = 100;        // breedte (y)
chassis_t = 3;          // dikte van de plaat
chassis_z = 5;          // onderkant chassisplaat, ongeveer 5 mm boven de vloer

/* [Wielen en motoren] */
wheel_d = 30;           // wieldiameter
wheel_w = 10;           // wielbreedte
wheel_z = wheel_d / 2;  // as op wielhoogte
motor_d = 12.5;         // N20-behuizing (ongeveer)
motor_l = 25;           // N20-lengte zonder as (ongeveer)
motor_x = -50;          // positie langs de robot
motor_y = 35;           // motorhart, binnen het chassis
cradle_size = [16, 26, 16];
wheel_y = motor_y + motor_l / 2 + 5 + wheel_w / 2;  // wiel buiten het chassis

/* [Batterijen 18650] */
cell_d = 18.5;
cell_l = 65;
cell_x = [-30, -7.5];   // twee cellen naast elkaar, langs de y-as
tube_wall = 1.5;
cell_z = chassis_z + chassis_t + cell_d / 2;

/* [Printplaat] */
pcb_w = 45;             // breedte langs x
pcb_l = 65;             // lengte langs y
pcb_x = 27;
post_h = 6;
post_d = 6;
hole_d = 3.2;
pcb_inset = 3;

/* [Sensorbalk] */
sensor_n = 8;
sensor_pitch = 10;
sensor_bar_l = 90;
sensor_bar_w = 12;
sensor_bar_x = 52;
sensor_bar_z = 2;       // ongeveer 2 mm boven de vloer

/* [Achterpaneel, knop en LED] */
rear_h = 25;            // hoogte van het paneel boven het chassis
btn_d = 12.5;           // gat voor drukknop 12 mm + speling
led_d = 3.4;
btn_z = 15;             // hoogte van de knop boven het chassis (23 mm boven de vloer)
led_y = 20;             // LED naast de knop

// --- onderdelen ---

module chassis() {
  translate([-chassis_l / 2, -chassis_w / 2, chassis_z])
    cube([chassis_l, chassis_w, chassis_t]);
}

// Houder voor de N20: blok met een gat waar de motor in past (as gaat naar buiten, langs y)
module motor_cradle() {
  difference() {
    cube(cradle_size, center = true);
    rotate([90, 0, 0]) cylinder(d = motor_d, h = motor_l + 4, center = true);
  }
}

// Eén 18650-houder: buis langs de y-as met een sleuf aan de bovenkant
module cell_holder() {
  difference() {
    rotate([90, 0, 0]) cylinder(d = cell_d + 2 * tube_wall, h = cell_l, center = true);
    rotate([90, 0, 0]) cylinder(d = cell_d, h = cell_l + 2, center = true);
    translate([0, 0, cell_d / 2 + 2]) cube([cell_d * 0.6, cell_l + 2, 6], center = true);
  }
}

// Vier pilaartjes voor de printplaat
module pcb_posts() {
  for (sx = [-1, 1], sy = [-1, 1])
    translate([pcb_x + sx * (pcb_w / 2 - pcb_inset), sy * (pcb_l / 2 - pcb_inset), chassis_z + chassis_t])
      difference() {
        cylinder(d = post_d, h = post_h);
        translate([0, 0, -1]) cylinder(d = hole_d, h = post_h + 2);
      }
}

// Balk met 8 gaten voor de IR-sensoren, onder de voorkant van het chassis
module sensor_bar() {
  difference() {
    translate([sensor_bar_x - sensor_bar_w / 2, -sensor_bar_l / 2, sensor_bar_z])
      cube([sensor_bar_w, sensor_bar_l, chassis_t]);
    for (i = [0 : sensor_n - 1])
      translate([sensor_bar_x, (i - (sensor_n - 1) / 2) * sensor_pitch, sensor_bar_z - 1])
        cylinder(d = 3.2, h = chassis_t + 2);
  }
}

// Achterpaneel met gat voor de knop (van achteren te bedienen) en voor de LED
module rear_panel() {
  difference() {
    translate([-chassis_l / 2, -chassis_w / 2, chassis_z + chassis_t])
      cube([3, chassis_w, rear_h]);
    translate([1.5, chassis_w / 2 + 0, btn_z])
      rotate([0, 90, 0]) cylinder(d = btn_d, h = 10, center = true);
    translate([1.5, chassis_w / 2 + led_y, btn_z])
      rotate([0, 90, 0]) cylinder(d = led_d, h = 10, center = true);
  }
}

// Glijvoet achteraan, zodat de robot niet kantelt
module skid() {
  translate([-chassis_l / 2 + 2, -10, 0])
    cube([10, 20, chassis_z]);
}

module wheel() {
  rotate([90, 0, 0]) cylinder(d = wheel_d, h = wheel_w, center = true);
}

module assembly() {
  chassis();
  skid();
  for (s = [-1, 1]) {
    translate([motor_x, s * motor_y, wheel_z]) motor_cradle();
    translate([motor_x, s * wheel_y, wheel_z]) wheel();
    % translate([motor_x, s * motor_y, wheel_z]) rotate([90, 0, 0]) cylinder(d = motor_d, h = motor_l, center = true);
  }
  for (i = [0 : 1]) translate([cell_x[i], 0, cell_z]) cell_holder();
  pcb_posts();
  % translate([pcb_x, 0, chassis_z + chassis_t + post_h + 0.8]) cube([pcb_w, pcb_l, 1.6], center = true);
  sensor_bar();
  rear_panel();
}

if (part == "assembly") assembly();
else if (part == "chassis") chassis();
else if (part == "motor_cradle") motor_cradle();
else if (part == "cell_holder") cell_holder();
else if (part == "pcb_posts") pcb_posts();
else if (part == "sensor_bar") sensor_bar();
else if (part == "rear_panel") rear_panel();
else if (part == "skid") skid();
