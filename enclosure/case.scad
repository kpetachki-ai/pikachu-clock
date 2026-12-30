// ESP32-C6-Touch-LCD-1.47 enclosure v2 (PLA): frame, base with standoff posts, upright stand.
// Print all parts flat on Z=0, no supports. Case stands in landscape, USB-C right, leaning back.
// Printed and fits. standoff_h, standoff_dx and standoff_dy were estimated from photos: adjust if your board differs.
// Parts: "frame", "base", "stand", "test_frame", "test_base", "test_stand", "assembly", "clash", "all"

// --- Which part to export? ---
// Options: "all", "frame", "base", "stand", "assembly" or a test piece (listed above)
part = "all";

// --- Module Dimensions (mm) ---
mod_L = 44.4;  // calipered
mod_W = 24.2;  // calipered
mod_H = 10.5;  // calipered

// Set to 6.0 - 8.0 if using the "-M" version with soldered pin headers
extra_back_depth = 0.0;

// --- Tolerances & Shell Geometry ---
clearance     = 0.20;   // XY clearance per side around module (0.35 test print was slightly loose)
z_clearance   = 0.25;   // Z headroom between bezel inside & base lip top
wall          = 2.5;    // outer wall thickness
top_bezel     = 2.0;    // front bezel plate thickness
bezel_lip     = 2.0;    // inward lip around screen window
win_offset_X  = 0.0;    // shift window away from USB-C if needed (negative = left)
win_r         = 2.0;    // LCD window corner radius
win_chamfer   = 0.8;    // 45 deg front LCD bezel bevel
inner_r = 3.5;  // board corners are about 5 mm; keep this below them
outer_r       = inner_r + wall;  // 4.0 mm (keeps 2.5 mm wall uniform at corners)

// --- Edge Softening (100% support-free on Z=0) ---
ef_r1         = 0.5;    // stage 1 bottom inset (45 deg from Z=0)
ef_h1         = 0.5;    // stage 1 height
ef_r2         = 0.4;    // stage 2 bottom inset (~33.7 deg from vertical)
ef_h2         = 0.6;    // stage 2 height
ef_tot        = ef_r1 + ef_r2;  // 0.9 mm total Z=0 inset
ef_h          = ef_h1 + ef_h2;  // 1.1 mm total soft-bevel height
seam_c        = 0.5;    // outer top rim bevel on frame, base & apron

// --- Snap-Fit Lip, Detents & Pry Notch ---
fit_tol         = 0.15;  // XY clearance per side between lip and frame inner wall
lip_H           = 2.5;   // height of raised snap-fit lip on base
lip_wall        = 1.6;   // thickness of raised lip ring
lip_chamfer     = 0.5;   // 45 deg top outer lead-in chamfer on base lip
detent_p        = 0.30;  // bump protrusion (0.15 mm snap interference past fit_tol)
detent_h        = 0.65;  // half-height of 45 deg detent ridge
detent_len      = 10.0;  // length of each detent ridge
detent_x_ctr    = -7.0;  // clear of both -X corner and button notches
detent_z_from_b = 1.15;  // ridge center above base_H (clears lip_chamfer by 0.20 mm)
pry_w           = 8.0;   // fingernail pry notch width on -X seam
pry_depth       = 1.0;   // pry notch depth (leaves 1.12 mm wall to inner groove)
pry_h           = 1.2;   // pry notch height

// --- Port & Side Button Cutouts (relative to inside +X wall) ---
usb_w           = 13.0;  // wide enough for USB-C cable plug housing
usb_slot_r      = 2.0;   // rounded bottom corners on USB-C slot
usb_cbore_w     = 15.5;  // flared outer relief for chunky cable boots
usb_cbore_r     = 3.0;   // rounded bottom corners on cable-boot relief
usb_cbore_depth = 1.0;   // leaves 1.5 mm thin wall right at USB-C socket
usb_z_start     = top_bezel + 5.6;  // 7.6 mm (5.6 mm behind bezel inside)

btn_offset = 6.7;  // 44.4 - 37.7, from the board USB end
btn_w           = 7.0;   // slot width for BOOT and RST tactile buttons
btn_r           = btn_w / 2;  // 3.5 mm pill-rounded semicircular bottom
btn_z_start     = top_bezel + 6.6;  // 8.6 mm (6.6 mm behind bezel inside)

// --- Both-Side Circular / Orb Thumb Scoops (BOOT & RST) ---
scoop_r         = 5.5;   // creates ~9.8 mm dia concave bowl on both outer walls
scoop_y_off     = 2.5;   // center offset outside outer wall (smooth ~31 deg overhang)
scoop_z_off     = 2.8;   // center offset from seam line (base_H / frame_H)

// --- Top Heat-Escape Vent Grill (frame -Y wall = assembled TOP edge) ---
vent_enabled    = true;
vent_count      = 7;      // number of vertical capsule slots
vent_w          = 2.0;    // slot width along X (1.0 mm radius arch -> support-free)
vent_h          = 6.2;    // total slot height along Z
vent_pitch      = 3.6;    // center-to-center spacing (1.6 mm rib between slots)
vent_x_ctr      = -7.0;   // centered in the clean span left of the BOOT/RST orb
vent_z_ctr      = 7.4;    // centered in the open cavity wall [2.0, 12.85]
vent_recess_d   = 0.45;   // subtle outer aesthetic recess depth
vent_recess_pad = 1.4;    // margin around the slot array for the recessed frame

// --- Hollowed Base, Apron & Wedge Dimensions ---
base_H          = 10.0;  // base thickness under housing
base_floor      = 2.2;   // floor thickness inside hollowed rear tray

// --- Board supports: posts meet the brass standoffs ---
standoff_h      = 10.5;  // ESTIMATE: screen face to standoff top
standoff_dx     = 38.0;  // ESTIMATE: standoff centres along the length
standoff_dy     = 17.6;  // ESTIMATE: standoff centres across the width
post_play       = 0.15;
post_d          = 3.6;   // contact pad
post_foot_d     = 5.0;

// --- Dovetail in the bottom edge of the base ---
dt_neck         = 6.5;   // at the outer face
dt_base         = 9.0;   // inside the wall
dt_depth        = 3.0;   // leaves 1.25 mm to the inner tray
dovetail_tol    = 0.20;  // per side
dt_slot_L       = 8.4;   // from the back face; closed beyond this

// --- Upright stand ---
lean            = 10;    // degrees backwards
stand_W         = 46;
stand_front     = 27;    // reach in front of the case's back face
stand_back      = 12;    // reach behind it
stand_t         = 5.1;   // height under the back face of the case

shrink_comp     = 1.003; // PLA

// --- Name engraved on the front of the stand ("" for none) ---
name_text       = "";
name_size       = 6;
name_depth      = 0.6;
name_z          = 4.8;   // letter centre above the desk

// --- Calculated Dimensions ---
inner_L         = mod_L + 2 * clearance;                  // 45.00 mm
inner_W         = mod_W + 2 * clearance;                  // 25.00 mm
cavity_mod_H    = mod_H + z_clearance + extra_back_depth; // 10.85 mm (+ pin depth)

outer_L         = inner_L + 2 * wall;                     // 50.00 mm
outer_W         = inner_W + 2 * wall;                     // 30.00 mm
frame_H         = top_bezel + cavity_mod_H + lip_H;       // 15.35 mm

win_L           = inner_L - 2 * bezel_lip;                // 41.00 mm
win_W           = inner_W - 2 * bezel_lip;                // 21.00 mm

lip_outer_L     = inner_L - 2 * fit_tol;                  // 44.70 mm
lip_outer_W     = inner_W - 2 * fit_tol;                  // 24.70 mm
lip_r           = max(0.5, inner_r - fit_tol);            // 1.35 mm
tray_L          = lip_outer_L - 2 * lip_wall;             // 41.50 mm
tray_W          = lip_outer_W - 2 * lip_wall;             // 21.50 mm
tray_r          = max(0.5, lip_r - lip_wall);             // 0.50 mm

btn_x           = mod_L / 2 - btn_offset;                 // 15.50 mm, from the board edge
detent_z_frm    = frame_H - detent_z_from_b;              // 14.20 mm on frame

$fn = 64;

// ============================================================
// Helper Modules
// ============================================================
module rrect2d(l, w, r) {
    rc = min(r, min(l, w) / 2 - 0.01);
    offset(r = rc)
        square([l - 2 * rc, w - 2 * rc], center = true);
}

module rounded_rect(l, w, h, r) {
    linear_extrude(height = h)
        rrect2d(l, w, r);
}

// Frame outer body: 2-stage soft Z=0 bevel + top seam chamfer (zero sharp rims)
module frame_outer_shell(l, w, h, r) {
    union() {
        hull() {
            linear_extrude(height = 0.01)
                rrect2d(l - 2 * ef_tot, w - 2 * ef_tot, max(0.3, r - ef_tot));
            translate([0, 0, ef_h1])
                linear_extrude(height = 0.01)
                    rrect2d(l - 2 * ef_r2, w - 2 * ef_r2, max(0.3, r - ef_r2));
        }
        hull() {
            translate([0, 0, ef_h1])
                linear_extrude(height = 0.01)
                    rrect2d(l - 2 * ef_r2, w - 2 * ef_r2, max(0.3, r - ef_r2));
            translate([0, 0, ef_h])
                linear_extrude(height = 0.01)
                    rrect2d(l, w, r);
        }
        translate([0, 0, ef_h])
            linear_extrude(height = h - ef_h - seam_c)
                rrect2d(l, w, r);
        hull() {
            translate([0, 0, h - seam_c])
                linear_extrude(height = 0.01)
                    rrect2d(l, w, r);
            translate([0, 0, h - 0.01])
                linear_extrude(height = 0.01)
                    rrect2d(l - 2 * seam_c, w - 2 * seam_c, max(0.3, r - seam_c));
        }
    }
}

// Base rear 2D profile with flush straight -Y edge (clipped inset = zero trench!)
module base_rear_2d(l, w, r, inset = 0) {
    rc = min(r, w / 2 - 0.01);
    intersection() {
        offset(delta = -inset)
            union() {
                rrect2d(l, w, rc);
                translate([-l / 2, -w / 2 - 2.0])
                    square([l, rc + 2.0]);
            }
        translate([-l, -w / 2])
            square([2 * l, w + 2.0]);
    }
}

module base_rear_block(l, w, h, r) {
    union() {
        hull() {
            linear_extrude(height = 0.01)
                base_rear_2d(l, w, r, ef_tot);
            translate([0, 0, ef_h1])
                linear_extrude(height = 0.01)
                    base_rear_2d(l, w, r, ef_r2);
        }
        hull() {
            translate([0, 0, ef_h1])
                linear_extrude(height = 0.01)
                    base_rear_2d(l, w, r, ef_r2);
            translate([0, 0, ef_h])
                linear_extrude(height = 0.01)
                    base_rear_2d(l, w, r, 0);
        }
        translate([0, 0, ef_h])
            linear_extrude(height = h - ef_h - seam_c)
                base_rear_2d(l, w, r, 0);
        hull() {
            translate([0, 0, h - seam_c])
                linear_extrude(height = 0.01)
                    base_rear_2d(l, w, r, 0);
            translate([0, 0, h - 0.01])
                linear_extrude(height = 0.01)
                    base_rear_2d(l, w, r, seam_c);
        }
    }
}

// Flat front shelf 2D profile with rounded front corners & flush straight +Y back edge
// Defined in local coords where Y=0 is apron_y_land and Y=-dt_flat_land is apron_y_front
module flat_shelf_2d(l, depth, r, inset = 0) {
    rc = min(r, min(l / 2 - 0.5, depth - 0.5));
    intersection() {
        offset(delta = -inset)
            union() {
                translate([0, -depth / 2 + 1.0])
                    rrect2d(l, depth + 2.0, rc);
            }
        translate([-l, -depth])
            square([2 * l, depth]);
    }
}

// Thin vertical beveled bar slice used to hull the sloped apron seamlessly
module apron_slice(y_pos, l, h) {
    translate([0, y_pos, 0])
        union() {
            linear_extrude(height = 0.01)
                square([l - 2 * ef_tot, 0.2], center = true);
            translate([0, 0, ef_h1])
                linear_extrude(height = 0.01)
                    square([l - 2 * ef_r2, 0.2], center = true);
            translate([0, 0, ef_h])
                linear_extrude(height = 0.01)
                    square([l, 0.2], center = true);
            translate([0, 0, h - seam_c])
                linear_extrude(height = 0.01)
                    square([l, 0.2], center = true);
            translate([0, 0, h - 0.01])
                linear_extrude(height = 0.01)
                    square([l - 2 * seam_c, 0.2], center = true);
        }
}

module dovetail_2d(base_w, neck_w, depth, root_ext = 0) {
    polygon(points = [
        [-neck_w / 2, -root_ext],
        [ neck_w / 2, -root_ext],
        [ neck_w / 2, 0],
        [ base_w / 2, depth],
        [-base_w / 2, depth],
        [-neck_w / 2, 0]
    ]);
}

module dovetail_profile(base_w, neck_w, depth, h, ch_bot = 0, ch_top = 0, root_ext = 0) {
    union() {
        if (ch_bot > 0) {
            hull() {
                linear_extrude(height = 0.01)
                    offset(delta = -ch_bot) dovetail_2d(base_w, neck_w, depth, root_ext);
                translate([0, 0, ch_bot])
                    linear_extrude(height = 0.01) dovetail_2d(base_w, neck_w, depth, root_ext);
            }
        }
        translate([0, 0, ch_bot])
            linear_extrude(height = h - ch_bot - ch_top + (ch_top > 0 ? 0.02 : 0))
                dovetail_2d(base_w, neck_w, depth, root_ext);
        if (ch_top > 0) {
            hull() {
                translate([0, 0, h - ch_top])
                    linear_extrude(height = 0.01) dovetail_2d(base_w, neck_w, depth, root_ext);
                translate([0, 0, h - 0.01])
                    linear_extrude(height = 0.01)
                        offset(delta = -ch_top) dovetail_2d(base_w, neck_w, depth, root_ext);
            }
        }
    }
}

module detent_bar_x(len, p, hh) {
    // 45 deg ridge extruded along X (local X -> +Y, local Y -> +Z)
    rotate([90, 0, 90])
        linear_extrude(height = len, center = true)
            polygon(points = [
                [0, -hh],
                [p, -hh + p],
                [p,  hh - p],
                [0,  hh]
            ]);
}

module detent_bar_y(len, p, hh) {
    // 45 deg ridge extruded along Y (local X -> +X, local Y -> +Z)
    rotate([90, 0, 0])
        linear_extrude(height = len, center = true)
            polygon(points = [
                [0, -hh],
                [p, -hh + p],
                [p,  hh - p],
                [0,  hh]
            ]);
}

// Pill-rounded horizontal U-slot extruded along Y (zero sharp bottom corners)
module button_pill_slot(side) {
    y_start = side > 0 ? inner_W / 2 - 0.5 : -outer_W / 2 - 0.5;
    hull() {
        translate([btn_x, y_start, btn_z_start + btn_r])
            rotate([-90, 0, 0])
                cylinder(h = wall + 1.5, r = btn_r);
        translate([btn_x - btn_w / 2, y_start, frame_H + 0.4])
            cube([btn_w, wall + 1.5, 0.2]);
    }
}

// Rounded-bottom rectangular U-slot extruded along X (for USB-C port & relief)
module usb_rounded_slot(x_start, x_len, w, z_bot, r) {
    rc = min(r, w / 2 - 0.01);
    hull() {
        for (sy = [-1, 1]) {
            translate([x_start, sy * (w / 2 - rc), z_bot + rc])
                rotate([0, 90, 0])
                    cylinder(h = x_len, r = rc);
        }
        translate([x_start, -w / 2, frame_H + 0.4])
            cube([x_len, w, 0.2]);
    }
}

// Concave spherical thumb well centered on button switch (side = +1 or -1)
module orb_thumb_scoop(side, z_center) {
    translate([btn_x, side * (outer_W / 2 + scoop_y_off), z_center])
        sphere(r = scoop_r);
}

// Vertical pill-capsule heat grill + subtle recessed surround on frame -Y wall
module top_vent_grill() {
    x_span = (vent_count - 1) * vent_pitch;
    r_slot = vent_w / 2;

    // Through-wall pill slots
    for (i = [0 : vent_count - 1]) {
        sx = vent_x_ctr - x_span / 2 + i * vent_pitch;
        hull() {
            for (sz = [-1, 1]) {
                translate([sx, -outer_W / 2 - 0.5, vent_z_ctr + sz * (vent_h / 2 - r_slot)])
                    rotate([-90, 0, 0])
                        cylinder(h = wall + 1.5, r = r_slot);
            }
        }
    }

    // Subtle recessed outer pill frame around the array
    if (vent_recess_d > 0) {
        rec_w = x_span + vent_w + 2 * vent_recess_pad;
        rec_h = vent_h + 2 * vent_recess_pad;
        rec_r = min(rec_h / 2 - 0.05, 2.2);
        translate([vent_x_ctr, -outer_W / 2 - 0.02, vent_z_ctr])
            rotate([-90, 0, 0])
                linear_extrude(height = vent_recess_d + 0.02)
                    rrect2d(rec_w, rec_h, rec_r);
    }
}

// Rounded corner post for pillowed dovetail wedge
module wedge_corner_post(x, y, h_top) {
    hull() {
        translate([x, y, 0])
            cylinder(h = 0.01, r = max(0.3, wedge_r - ef_tot));
        translate([x, y, ef_h1])
            cylinder(h = 0.01, r = max(0.3, wedge_r - ef_r2));
        translate([x, y, ef_h])
            cylinder(h = max(0.1, h_top - wedge_top_r - ef_h), r = wedge_r);
        translate([x, y, h_top - wedge_top_r])
            rotate_extrude()
                translate([wedge_r - wedge_top_r, 0, 0])
                    circle(r = wedge_top_r);
    }
}

// ============================================================
// Part 1: Front Frame / Housing (prints bezel-down on Z=0)
// ============================================================
module enclosure_frame() {
    difference() {
        // Outer rounded shell: 2-stage Z=0 bevel + top seam chamfer
        frame_outer_shell(outer_L, outer_W, frame_H, outer_r);

        // Main internal cavity (open at Z=frame_H for base snap-in)
        translate([0, 0, top_bezel])
            rounded_rect(inner_L, inner_W, cavity_mod_H + lip_H + 0.5, inner_r);

        // Front LCD viewing window with exact 45 deg front bevel
        translate([win_offset_X, 0, 0]) {
            translate([0, 0, -0.1])
                rounded_rect(win_L, win_W, top_bezel + 0.3, win_r);
            hull() {
                translate([0, 0, -0.02])
                    linear_extrude(height = 0.04)
                        rrect2d(win_L + 2 * win_chamfer, win_W + 2 * win_chamfer, win_r + win_chamfer);
                translate([0, 0, win_chamfer])
                    linear_extrude(height = 0.01)
                        rrect2d(win_L, win_W, win_r);
            }
        }

        // Rounded-bottom USB-C U-slot (+X wall) + flared rounded cable-boot relief
        usb_rounded_slot(inner_L / 2 - 0.5, wall + 1.5, usb_w, usb_z_start, usb_slot_r);
        hull() {
            usb_rounded_slot(outer_L / 2 - usb_cbore_depth, 0.05, usb_w, usb_z_start, usb_slot_r);
            usb_rounded_slot(outer_L / 2 - 0.01, 0.6, usb_cbore_w, usb_z_start - 0.8, usb_cbore_r);
        }

        // Symmetrical pill-rounded BOOT & RST button cutouts (-Y & +Y)
        button_pill_slot(-1);
        button_pill_slot( 1);

        // Matching concave orb thumb scoops on BOTH switch sides (-Y & +Y)
        orb_thumb_scoop(-1, frame_H - scoop_z_off);
        orb_thumb_scoop( 1, frame_H - scoop_z_off);

        // 3x matching 45 deg snap-fit detent grooves (clear of buttons & orbs)
        translate([detent_x_ctr, inner_W / 2 - 0.02, detent_z_frm])
            detent_bar_x(detent_len + 0.8, detent_p + 0.08, detent_h + 0.15);
        translate([detent_x_ctr, -inner_W / 2 + 0.02, detent_z_frm])
            mirror([0, 1, 0])
                detent_bar_x(detent_len + 0.8, detent_p + 0.08, detent_h + 0.15);
        translate([-inner_L / 2 + 0.02, 0, detent_z_frm])
            mirror([1, 0, 0])
                detent_bar_y(detent_len + 0.8, detent_p + 0.08, detent_h + 0.15);

        // Softened rounded -X fingernail pry notch for opening detent snap
        hull() {
            for (sy = [-1, 1]) {
                translate([-outer_L / 2 - 0.1, sy * (pry_w / 2 - 0.6), frame_H - pry_h + 0.6])
                    rotate([0, 90, 0])
                        cylinder(h = pry_depth + 0.1, r = 0.6);
            }
            translate([-outer_L / 2 - 0.1, -pry_w / 2, frame_H + 0.1])
                cube([pry_depth + 0.1, pry_w, 0.2]);
        }

        // Top heat-escape capsule grill (frame -Y = assembled TOP edge)
        if (vent_enabled) {
            top_vent_grill();
        }
    }
}

// ============================================================
// Part 2: Hollowed base with standoff posts and bottom dovetail slot
// ============================================================
post_top = base_H + (frame_H - top_bezel - standoff_h) - post_play;

module dt_2d(neck, wide, d, root = 0) {
    polygon([[-neck/2, -root], [neck/2, -root], [neck/2, 0], [wide/2, d], [-wide/2, d], [-neck/2, 0]]);
}

module enclosure_base() {
    difference() {
        union() {
            frame_outer_shell(outer_L, outer_W, base_H, outer_r);
            translate([0, 0, base_H]) {
                difference() {
                    union() {
                        rounded_rect(lip_outer_L, lip_outer_W, lip_H - lip_chamfer, lip_r);
                        hull() {
                            translate([0, 0, lip_H - lip_chamfer])
                                linear_extrude(height = 0.01) rrect2d(lip_outer_L, lip_outer_W, lip_r);
                            translate([0, 0, lip_H - 0.01])
                                linear_extrude(height = 0.01)
                                    rrect2d(lip_outer_L - 2 * lip_chamfer, lip_outer_W - 2 * lip_chamfer,
                                            max(0.3, lip_r - lip_chamfer));
                        }
                    }
                    translate([0, 0, -0.1]) rounded_rect(tray_L, tray_W, lip_H + 0.3, tray_r);
                }
                translate([detent_x_ctr, lip_outer_W / 2 - 0.02, detent_z_from_b])
                    detent_bar_x(detent_len, detent_p, detent_h);
                translate([detent_x_ctr, -lip_outer_W / 2 + 0.02, detent_z_from_b])
                    mirror([0, 1, 0]) detent_bar_x(detent_len, detent_p, detent_h);
                translate([-lip_outer_L / 2 + 0.02, 0, detent_z_from_b])
                    mirror([1, 0, 0]) detent_bar_y(detent_len, detent_p, detent_h);
            }
        }

        translate([0, 0, base_floor])
            rounded_rect(tray_L, tray_W, base_H - base_floor + 0.2, tray_r);

        // Lip notches: USB-C and both buttons
        translate([lip_outer_L / 2 - lip_wall - 0.5, -usb_w / 2, base_H - 0.1])
            cube([lip_wall + 1.5, usb_w, lip_H + 0.4]);
        translate([btn_x - btn_w / 2, -lip_outer_W / 2 - 0.5, base_H - 0.1])
            cube([btn_w, lip_wall + 1.5, lip_H + 0.4]);
        translate([btn_x - btn_w / 2, lip_outer_W / 2 - lip_wall - 1.0, base_H - 0.1])
            cube([btn_w, lip_wall + 1.5, lip_H + 0.4]);

        // Dovetail slot in the bottom edge, open at the back face, closed at dt_slot_L
        translate([0, -outer_W / 2, -0.1])
            linear_extrude(height = dt_slot_L + 0.1) dt_2d(dt_neck, dt_base, dt_depth, 0.5);

        orb_thumb_scoop(-1, base_H + scoop_z_off);
        orb_thumb_scoop( 1, base_H + scoop_z_off);
    }

    // Four posts that hold the board against the screen window
    for (sx = [-1, 1], sy = [-1, 1])
        translate([sx * standoff_dx / 2, sy * standoff_dy / 2, base_floor - 0.1]) {
            cylinder(h = 3, d1 = post_foot_d, d2 = post_d);
            cylinder(h = post_top - base_floor + 0.1, d = post_d);
        }
}

// ============================================================
// Part 3: Upright stand. Desk face on Z=0, front of the case towards -Y.
// ============================================================
// local frame: x = width, y = -(depth from back face), z = up from the case's bottom face
module on_case_plane() {
    translate([0, 0, stand_t]) rotate([-lean, 0, 0]) children();
}

module stand() {
    difference() {
        hull() {
            on_case_plane()
                translate([0, (stand_back - stand_front) / 2, -0.01])
                    linear_extrude(height = 0.01) rrect2d(stand_W, stand_front + stand_back, 4);
            linear_extrude(height = 0.01)
                projection() on_case_plane()
                    translate([0, (stand_back - stand_front) / 2, -0.01])
                        linear_extrude(height = 0.01) rrect2d(stand_W, stand_front + stand_back, 4);
        }
        // opening under the lower button
        on_case_plane()
            translate([btn_x - 6, -19, -30]) cube([12, 13, 40]);
        // name, cut into the upright front face
        translate([0, -stand_front * cos(lean) + name_depth, name_z])
            rotate([90, 0, 0])
                linear_extrude(height = name_depth + 1)
                    text(name_text, size = name_size, font = "DejaVu Sans:style=Bold",
                         halign = "center", valign = "center");
    }
    // male dovetail
    on_case_plane()
        rotate([90, 0, 0])
            linear_extrude(height = dt_slot_L - 0.2)
                dt_2d(dt_neck - 2 * dovetail_tol, dt_base - 2 * dovetail_tol, dt_depth - 0.2, 0.6);
}

// ============================================================
// Assembly, clash check, fit tests and export
// ============================================================
module place_case() {
    on_case_plane() translate([0, 0, outer_W / 2]) rotate([90, 0, 0]) children();
}
module frame_on_base() {
    translate([0, 0, base_H + frame_H]) rotate([180, 0, 0]) enclosure_frame();
}
module out() { scale(shrink_comp) children(); }

if (part == "frame") out() enclosure_frame();
else if (part == "base") out() enclosure_base();
else if (part == "stand") out() stand();
else if (part == "test_frame")  // window end: board pocket fit
    out() intersection() { enclosure_frame(); translate([-40, -30, 0]) cube([80, 60, 5]); }
else if (part == "test_base")   // lip, detents, posts and dovetail slot
    out() enclosure_base();
else if (part == "test_stand")  // dovetail tab only
    out() intersection() { stand(); translate([-8, -12, 0]) cube([16, 16, 20]); }
else if (part == "assembly") {
    color("white") stand();
    place_case() { color("red") enclosure_base(); color("gold", 0.6) frame_on_base(); }
}
else if (part == "clash_parts") intersection() { enclosure_base(); frame_on_base(); }
else if (part == "clash_stand") intersection() { stand(); place_case() { enclosure_base(); frame_on_base(); } }
else out() {
    translate([ 40,  24, 0]) enclosure_frame();
    translate([-40,  24, 0]) stand();
    translate([  0, -20, 0]) enclosure_base();
}
