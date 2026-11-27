/*
 * ============================================================================
 * Mahatma Gandhi Institute of Technology (Autonomous)
 * Course   : Programming for Problem Solving (CS101ES)
 * Branch   : B.Tech. I Semester (ECE-1) | Academic Year: 2026-27 (MR-25)
 * Roll No  : 26261A0403
 * File     : personal_assignment.c
 * Contents : Five complete C programs corresponding to Questions 1 to 5
 *            of the Additional Assignment.
 *
 * Compile  : gcc -Wall -Wextra -std=c99 personal_assignment.c -lm -o personal_assignment
 * Run      : ./personal_assignment
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

/* ============================================================================
 * UTILITY: Clear remaining input buffer after scanf
 * ============================================================================ */
static void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard */
    }
}

/* ============================================================================
 * QUESTION 1: Quadratic Calibration of a Dosing Pump
 * - Solves a*x^2 + b*x + c = 0 with integer coefficients a, b, c.
 * - Handles a == 0 (linear / degenerate cases) without dividing by zero.
 * - Accepts only real, nonnegative roots in [min_dose, max_dose] (sample: [0, 3]).
 * - Rule: If two roots are feasible, prefer the smaller dose.
 * ============================================================================ */

typedef enum {
    Q1_OK = 0,
    Q1_ERR_INVALID_INTERVAL,
    Q1_ERR_DEGENERATE_NO_SOL,
    Q1_ERR_DEGENERATE_INFINITE,
    Q1_ERR_NEGATIVE_DISC,
    Q1_ERR_OUT_OF_RANGE
} Q1Status;

static const char *q1_status_str(Q1Status st) {
    switch (st) {
        case Q1_OK:                      return "OK (Feasible dose found)";
        case Q1_ERR_INVALID_INTERVAL:    return "ERROR: Invalid operating interval";
        case Q1_ERR_DEGENERATE_NO_SOL:   return "ERROR: Degenerate equation (0 = c, no solution)";
        case Q1_ERR_DEGENERATE_INFINITE: return "ERROR: Degenerate equation (0 = 0, infinite solutions)";
        case Q1_ERR_NEGATIVE_DISC:       return "ERROR: Negative discriminant (no real roots)";
        case Q1_ERR_OUT_OF_RANGE:        return "ERROR: Real root(s) outside permitted interval";
        default:                         return "ERROR: Unknown status";
    }
}

static Q1Status solve_dosing_pump(int a, int b, int c,
                                  double min_dose, double max_dose,
                                  double *selected_dose) {
    const double EPS = 1e-9;

    /* 1. Validate operating interval before any computation */
    if (min_dose < 0.0 || max_dose < min_dose || selected_dose == NULL) {
        return Q1_ERR_INVALID_INTERVAL;
    }

    /* 2. Handle leading coefficient a == 0 (linear / degenerate) */
    if (a == 0) {
        if (b == 0) {
            return (c == 0) ? Q1_ERR_DEGENERATE_INFINITE : Q1_ERR_DEGENERATE_NO_SOL;
        }
        double root = -(double)c / (double)b;
        if (root >= min_dose - EPS && root <= max_dose + EPS) {
            *selected_dose = (fabs(root) < EPS) ? 0.0 : root;
            return Q1_OK;
        }
        return Q1_ERR_OUT_OF_RANGE;
    }

    /* 3. Quadratic case (a != 0): compute discriminant using double to avoid overflow */
    double disc = (double)b * (double)b - 4.0 * (double)a * (double)c;
    if (disc < -EPS) {
        return Q1_ERR_NEGATIVE_DISC;
    }
    if (disc < 0.0) {
        disc = 0.0; /* clamp tiny negative floating-point noise */
    }

    double sqrt_d = sqrt(disc);
    double r1 = (-(double)b - sqrt_d) / (2.0 * (double)a);
    double r2 = (-(double)b + sqrt_d) / (2.0 * (double)a);

    /* Ensure r1 <= r2 so checking r1 first naturally prefers the smaller dose */
    if (r1 > r2) {
        double tmp = r1;
        r1 = r2;
        r2 = tmp;
    }

    int r1_ok = (r1 >= min_dose - EPS && r1 <= max_dose + EPS);
    int r2_ok = (r2 >= min_dose - EPS && r2 <= max_dose + EPS);

    if (r1_ok) {
        *selected_dose = (fabs(r1) < EPS) ? 0.0 : r1;
        return Q1_OK;
    } else if (r2_ok) {
        *selected_dose = (fabs(r2) < EPS) ? 0.0 : r2;
        return Q1_OK;
    }

    return Q1_ERR_OUT_OF_RANGE;
}

static void program1_dosing_pump(int run_demo_only) {
    printf("\n================ QUESTION 1: DOSING PUMP CALIBRATION ================\n");

    /* Five-case test suite matching assignment specification */
    struct {
        const char *desc;
        int a, b, c;
        double low, high;
    } tests[5] = {
        {"Sample (two feasible roots -> prefer smaller)", 2, -7, 3, 0.0, 3.0},
        {"Linear case (a = 0, b = 2, c = -3 -> x = 1.5)", 0, 2, -3, 0.0, 3.0},
        {"Negative discriminant (x^2 + 2x + 5 = 0)",      1, 2, 5, 0.0, 3.0},
        {"Out-of-range roots (x^2 - 9x + 20 = 0)",        1, -9, 20, 0.0, 3.0},
        {"Degenerate (a = 0, b = 0, c = 4 -> no sol)",    0, 0, 4, 0.0, 3.0}
    };

    printf("Built-in 5-case test suite:\n");
    for (int i = 0; i < 5; i++) {
        double dose = -1.0;
        Q1Status st = solve_dosing_pump(tests[i].a, tests[i].b, tests[i].c,
                                        tests[i].low, tests[i].high, &dose);
        printf("  Case %d [%s]: (%dx^2 + %dx + %d = 0, [%.1f, %.1f])\n",
               i + 1, tests[i].desc, tests[i].a, tests[i].b, tests[i].c,
               tests[i].low, tests[i].high);
        if (st == Q1_OK) {
            printf("    -> Result: %s | Selected Dose = %.4f\n", q1_status_str(st), dose);
        } else {
            printf("    -> Result: %s\n", q1_status_str(st));
        }
    }

    if (!run_demo_only) {
        int a, b, c;
        double low, high, dose = -1.0;
        printf("\nEnter custom integer coefficients (a b c): ");
        if (scanf("%d %d %d", &a, &b, &c) == 3) {
            printf("Enter permitted interval [min max] (e.g., 0 3): ");
            if (scanf("%lf %lf", &low, &high) == 2) {
                Q1Status st = solve_dosing_pump(a, b, c, low, high, &dose);
                if (st == Q1_OK) {
                    printf("Selected Dose = %.4f (%s)\n", dose, q1_status_str(st));
                } else {
                    printf("%s\n", q1_status_str(st));
                }
            }
        }
        clear_input_buffer();
    }
}

/* ============================================================================
 * QUESTION 2: Acidity (pH) & Turbidity Sample Classification
 * - Hazard  : pH < 6.5 || pH > 8.5 || turbidity > 5.0
 * - Caution : pH < 7.0 || turbidity > 3.0   (only if not Hazard)
 * - Safe    : otherwise
 * - Missing : -1 (must NOT be silently treated as zero; reject record)
 * - Invalid : pH < 0 || pH > 14 || turbidity < 0 (reject record)
 * - State-update invariant: rejected records never alter batch failure counts.
 * ============================================================================ */

typedef enum {
    CLASS_SAFE = 0,
    CLASS_CAUTION,
    CLASS_HAZARD,
    CLASS_REJECTED_MISSING,
    CLASS_REJECTED_INVALID
} SampleClass;

static const char *sample_class_str(SampleClass c) {
    switch (c) {
        case CLASS_SAFE:             return "SAFE";
        case CLASS_CAUTION:          return "CAUTION";
        case CLASS_HAZARD:           return "HAZARD";
        case CLASS_REJECTED_MISSING: return "REJECTED (Missing = -1)";
        case CLASS_REJECTED_INVALID: return "REJECTED (Out-of-domain)";
        default:                     return "UNKNOWN";
    }
}

static SampleClass classify_sample(double ph, double turbidity) {
    const double EPS = 1e-9;

    /* 1. Explicitly check sentinel -1 BEFORE any range or threshold comparison */
    if (fabs(ph - (-1.0)) < EPS || fabs(turbidity - (-1.0)) < EPS) {
        return CLASS_REJECTED_MISSING;
    }

    /* 2. Reject physically impossible readings */
    if (ph < 0.0 || ph > 14.0 || turbidity < 0.0) {
        return CLASS_REJECTED_INVALID;
    }

    /* 3. Ordered if-else chain: highest severity (Hazard) evaluated first */
    if (ph < 6.5 || ph > 8.5 || turbidity > 5.0) {
        return CLASS_HAZARD;
    } else if (ph < 7.0 || turbidity > 3.0) {
        return CLASS_CAUTION;
    } else {
        return CLASS_SAFE;
    }
}

static void program2_water_classification(int run_demo_only) {
    printf("\n================ QUESTION 2: WATER SAMPLE CLASSIFICATION ================\n");

    struct {
        const char *label;
        double ph;
        double turbidity;
    } batch_demo[] = {
        {"Exact boundary (pH=6.5, turb=3.0)",       6.5,  3.0},
        {"Overlapping Hazard+Caution (6.0, 4.0)",   6.0,  4.0},
        {"Missing turbidity (-1 sentinel)",         7.2, -1.0},
        {"Invalid pH (-5.0, 2.0)",                 -5.0,  2.0},
        {"Exact safe boundary (pH=7.0, turb=3.0)",  7.0,  3.0},
        {"High turbidity hazard (pH=7.5, turb=5.1)",7.5,  5.1}
    };
    int n_demo = (int)(sizeof(batch_demo) / sizeof(batch_demo[0]));

    int safe_cnt = 0, caution_cnt = 0, hazard_cnt = 0, rejected_cnt = 0;

    printf("Simulated Batch #1:\n");
    for (int i = 0; i < n_demo; i++) {
        SampleClass cls = classify_sample(batch_demo[i].ph, batch_demo[i].turbidity);
        printf("  Sample %d [%-40s] (pH=%5.1f, turb=%4.1f) -> %s\n",
               i + 1, batch_demo[i].label, batch_demo[i].ph, batch_demo[i].turbidity,
               sample_class_str(cls));

        /* State-update invariant: only valid records update classification counts */
        if (cls == CLASS_HAZARD) {
            hazard_cnt++;
        } else if (cls == CLASS_CAUTION) {
            caution_cnt++;
        } else if (cls == CLASS_SAFE) {
            safe_cnt++;
        } else {
            rejected_cnt++;
        }
    }

    printf("Batch Summary -> Safe: %d | Caution: %d | Hazard (Failures): %d | Rejected: %d\n",
           safe_cnt, caution_cnt, hazard_cnt, rejected_cnt);

    if (!run_demo_only) {
        int n;
        printf("\nEnter number of custom samples to classify (0 to skip): ");
        if (scanf("%d", &n) == 1 && n > 0) {
            int s = 0, c = 0, h = 0, r = 0;
            for (int i = 0; i < n; i++) {
                double ph, turb;
                printf("  Sample %d (pH turbidity, use -1 for missing): ", i + 1);
                if (scanf("%lf %lf", &ph, &turb) != 2) {
                    clear_input_buffer();
                    printf("  Invalid input format; skipping.\n");
                    r++;
                    continue;
                }
                SampleClass cls = classify_sample(ph, turb);
                printf("    -> %s\n", sample_class_str(cls));
                if (cls == CLASS_HAZARD) h++;
                else if (cls == CLASS_CAUTION) c++;
                else if (cls == CLASS_SAFE) s++;
                else r++;
            }
            printf("Custom Batch -> Safe: %d | Caution: %d | Hazard: %d | Rejected: %d\n",
                   s, c, h, r);
        }
        clear_input_buffer();
    }
}

/* ============================================================================
 * QUESTION 3: Plant-by-Day Matrix Ranking
 * - Max 8 plants, max 8 days; -1 represents a missing reading.
 * - Mean computed ONLY over valid readings (never divide by total days).
 * - Rule: Plants with no valid readings are reported separately.
 * - Handles duplicate plant keys and tied ranks cleanly.
 * ============================================================================ */

#define MAX_PLANTS 8
#define MAX_DAYS   8

static void rank_plants(int num_plants, int num_days,
                        const int plant_codes[MAX_PLANTS],
                        const double readings[MAX_PLANTS][MAX_DAYS]) {
    int valid_idx[MAX_PLANTS];
    double valid_mean[MAX_PLANTS];
    int valid_count = 0;

    int no_data_idx[MAX_PLANTS];
    int no_data_count = 0;

    int dup_flags[MAX_PLANTS] = {0};

    /* Detect duplicate plant codes */
    for (int i = 0; i < num_plants; i++) {
        for (int j = 0; j < i; j++) {
            if (plant_codes[i] == plant_codes[j]) {
                dup_flags[i] = 1;
                break;
            }
        }
    }

    /* Compute per-plant valid-reading averages */
    for (int i = 0; i < num_plants; i++) {
        if (dup_flags[i]) {
            printf("  [Notice] Duplicate plant code %d at row %d ignored.\n",
                   plant_codes[i], i + 1);
            continue;
        }
        double sum = 0.0;
        int cnt = 0;
        for (int d = 0; d < num_days; d++) {
            if (readings[i][d] >= 0.0) { /* -1 is missing */
                sum += readings[i][d];
                cnt++;
            }
        }
        if (cnt == 0) {
            no_data_idx[no_data_count++] = i;
        } else {
            valid_idx[valid_count] = i;
            valid_mean[valid_count] = sum / (double)cnt;
            valid_count++;
        }
    }

    /* Sort valid plants descending by mean; tie-break ascending by plant_code */
    const double EPS = 1e-9;
    for (int i = 0; i < valid_count - 1; i++) {
        for (int j = 0; j < valid_count - 1 - i; j++) {
            int swap_needed = 0;
            if (valid_mean[j] < valid_mean[j + 1] - EPS) {
                swap_needed = 1;
            } else if (fabs(valid_mean[j] - valid_mean[j + 1]) <= EPS &&
                       plant_codes[valid_idx[j]] > plant_codes[valid_idx[j + 1]]) {
                swap_needed = 1;
            }
            if (swap_needed) {
                double tm = valid_mean[j];
                valid_mean[j] = valid_mean[j + 1];
                valid_mean[j + 1] = tm;

                int ti = valid_idx[j];
                valid_idx[j] = valid_idx[j + 1];
                valid_idx[j + 1] = ti;
            }
        }
    }

    /* Print ranked plants with competition ranking for ties (e.g. 1, 2, 2, 4) */
    printf("\n  Ranked Plants (by Mean Valid Reading):\n");
    if (valid_count == 0) {
        printf("    (No plants with valid readings)\n");
    } else {
        int current_rank = 1;
        for (int i = 0; i < valid_count; i++) {
            if (i > 0 && fabs(valid_mean[i] - valid_mean[i - 1]) > EPS) {
                current_rank = i + 1;
            }
            printf("    Rank %d | Plant Code: %d | Mean Valid Reading: %.2f\n",
                   current_rank, plant_codes[valid_idx[i]], valid_mean[i]);
        }
    }

    /* Report plants with no valid readings separately */
    printf("\n  Plants With No Valid Readings (Reported Separately):\n");
    if (no_data_count == 0) {
        printf("    (None)\n");
    } else {
        for (int i = 0; i < no_data_count; i++) {
            printf("    Plant Code: %d (all readings missing)\n",
                   plant_codes[no_data_idx[i]]);
        }
    }
}

static void program3_plant_ranking(int run_demo_only) {
    printf("\n================ QUESTION 3: PLANT-BY-DAY MATRIX RANKING ================\n");

    /* Adversarial 6-record dataset:
     * - Duplicate key: Plant 101 appears twice
     * - Empty valid subset: Plant 104 has all -1
     * - Tied primary rank: Plant 102 and Plant 103 both have mean 8.00
     */
    int codes[MAX_PLANTS] = {101, 102, 103, 104, 101, 105};
    double mat[MAX_PLANTS][MAX_DAYS] = {
        { 10.0,  -1.0,  8.0,  -1.0 }, /* Plant 101: mean = 9.00 (2 valid) */
        {  8.0,   8.0, -1.0,  -1.0 }, /* Plant 102: mean = 8.00 (tied)    */
        {  6.0,  10.0,  8.0,  -1.0 }, /* Plant 103: mean = 8.00 (tied)    */
        { -1.0,  -1.0, -1.0,  -1.0 }, /* Plant 104: no valid readings     */
        {  5.0,   5.0,  5.0,   5.0 }, /* Plant 101: duplicate key         */
        {  4.0,  -1.0,  6.0,   5.0 }  /* Plant 105: mean = 5.00           */
    };

    printf("Adversarial 6-plant x 4-day Demo:\n");
    rank_plants(6, 4, codes, mat);

    if (!run_demo_only) {
        int p, d;
        printf("\nEnter custom plants (1..%d) and days (1..%d), or 0 0 to skip: ",
               MAX_PLANTS, MAX_DAYS);
        if (scanf("%d %d", &p, &d) == 2 && p >= 1 && p <= MAX_PLANTS && d >= 1 && d <= MAX_DAYS) {
            int custom_codes[MAX_PLANTS];
            double custom_mat[MAX_PLANTS][MAX_DAYS];
            for (int i = 0; i < p; i++) {
                printf("  Plant %d code: ", i + 1);
                scanf("%d", &custom_codes[i]);
                printf("  Enter %d daily readings (-1 for missing): ", d);
                for (int j = 0; j < d; j++) {
                    scanf("%lf", &custom_mat[i][j]);
                }
            }
            rank_plants(p, d, custom_codes, custom_mat);
        }
        clear_input_buffer();
    }
}

/* ============================================================================
 * QUESTION 4: Safe Station Labels & Bounded "station / status" Display Line
 * - Station buffer and display buffer are each 32 bytes including '\0'.
 * - Whole-line input with embedded spaces via fgets().
 * - Defined empty-line policy: reject empty/whitespace-only labels.
 * - Full equality comparison via strcmp() (avoids strncmp/strstr prefix bugs).
 * - Safe bounded formatting via snprintf() (handles variable-length status).
 * ============================================================================ */

#define STATION_BUF_SIZE 32
#define DISPLAY_BUF_SIZE 32

static int is_blank_line(const char *s) {
    while (*s != '\0') {
        if (!isspace((unsigned char)*s)) {
            return 0;
        }
        s++;
    }
    return 1;
}

/* Safely strip trailing newline and discard excess line characters if truncated */
static int read_station_line(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        /* Line exceeded buffer size; flush remainder of stdin line */
        clear_input_buffer();
    }
    return 1;
}

/* Bounded formatting: always null-terminated within DISPLAY_BUF_SIZE (32 bytes) */
static int format_station_display(char *display_buf, size_t display_size,
                                  const char *station, const char *status) {
    if (display_buf == NULL || station == NULL || status == NULL || display_size == 0) {
        return -1;
    }
    int written = snprintf(display_buf, display_size, "%s / %s", station, status);
    /* Return 1 if truncated, 0 if fit completely */
    return (written >= (int)display_size) ? 1 : 0;
}

static void program4_station_labels(int run_demo_only) {
    printf("\n================ QUESTION 4: STATION LABELS & DISPLAY ================\n");

    const char *s_empty   = "";
    const char *s_prefix1 = "North Pump";
    const char *s_prefix2 = "North Pump 2";
    const char *statuses[] = {"OK", "CAUTION", "HAZARD_OVERFLOW_ALERT"};
    char display[DISPLAY_BUF_SIZE];

    /* 1. Empty-line policy */
    printf("  Test 1 (Empty line): \"%s\" -> %s\n",
           s_empty, is_blank_line(s_empty) ? "REJECTED (Empty label policy)" : "ACCEPTED");

    /* 2. Exact equality comparison with identical prefixes & embedded spaces */
    printf("  Test 2 (Prefix comparison): \"%s\" vs \"%s\"\n", s_prefix1, s_prefix2);
    printf("    -> strcmp() result: %s (exact match required)\n",
           (strcmp(s_prefix1, s_prefix2) == 0) ? "EQUAL" : "DIFFERENT");

    /* 3. Bounded formatting as status text changes length between readings */
    printf("  Test 3 (Bounded 32-byte display with variable-length status):\n");
    for (int i = 0; i < 3; i++) {
        int truncated = format_station_display(display, DISPLAY_BUF_SIZE,
                                               s_prefix2, statuses[i]);
        printf("    Reading %d -> \"%s\" (len=%zu, %s)\n",
               i + 1, display, strlen(display),
               truncated ? "SAFELY TRUNCATED" : "FITS");
    }

    if (!run_demo_only) {
        char st1[STATION_BUF_SIZE], st2[STATION_BUF_SIZE], status[STATION_BUF_SIZE];
        printf("\nEnter Station Label 1 (spaces allowed, blank to skip): ");
        if (read_station_line(st1, STATION_BUF_SIZE) && !is_blank_line(st1)) {
            printf("Enter Station Label 2 (spaces allowed): ");
            if (read_station_line(st2, STATION_BUF_SIZE) && !is_blank_line(st2)) {
                printf("  Exact comparison (strcmp): %s\n",
                       (strcmp(st1, st2) == 0) ? "MATCH" : "NO MATCH");
            } else {
                printf("  Station Label 2 rejected (empty line policy).\n");
            }
            printf("Enter Status text: ");
            if (read_station_line(status, STATION_BUF_SIZE) && !is_blank_line(status)) {
                int trunc = format_station_display(display, DISPLAY_BUF_SIZE, st1, status);
                printf("  Bounded Display: \"%s\" (%s)\n",
                       display, trunc ? "truncated to 31 chars" : "fits");
            }
        }
    }
}

/* ============================================================================
 * QUESTION 5: Modular Decomposition with Output Parameters (No Globals)
 * - Independent functions: validate_inputs(), compute_raw_dose(),
 *   execute_dosing_pipeline(), and report_status().
 * - No global state (no global last_dose).
 * - Transactional output guarantee: caller-initialized output parameters
 *   (*out_dose, *out_err) remain unchanged on failure, even if failure happens
 *   AFTER an intermediate result is computed.
 * ============================================================================ */

typedef enum {
    MOD_OK = 0,
    MOD_ERR_NULL_PTR,
    MOD_ERR_INVALID_FLOW,
    MOD_ERR_INVALID_CONC,
    MOD_ERR_DOSE_EXCEEDS_LIMIT
} ModError;

/* Independent Function 1: Input Validation */
static ModError validate_dosing_inputs(double flow_rate, double concentration, double max_limit) {
    if (flow_rate <= 0.0) {
        return MOD_ERR_INVALID_FLOW;
    }
    if (concentration < 0.0 || max_limit <= 0.0) {
        return MOD_ERR_INVALID_CONC;
    }
    return MOD_OK;
}

/* Independent Function 2: Pure Dose Computation (callable independently) */
static ModError compute_dose_only(double flow_rate, double concentration, double *out_dose) {
    if (out_dose == NULL) {
        return MOD_ERR_NULL_PTR;
    }
    /* Compute into local temporary first */
    double intermediate = flow_rate * concentration;
    *out_dose = intermediate;
    return MOD_OK;
}

/* Independent Function 3: Status Reporting */
static void report_mod_status(ModError err, double dose) {
    switch (err) {
        case MOD_OK:
            printf("    [Status] OK | Active Dose = %.3f\n", dose);
            break;
        case MOD_ERR_NULL_PTR:
            printf("    [Status] FAIL (Null output pointer) | Dose unchanged = %.3f\n", dose);
            break;
        case MOD_ERR_INVALID_FLOW:
            printf("    [Status] FAIL (Invalid flow rate) | Dose unchanged = %.3f\n", dose);
            break;
        case MOD_ERR_INVALID_CONC:
            printf("    [Status] FAIL (Invalid concentration/limit) | Dose unchanged = %.3f\n", dose);
            break;
        case MOD_ERR_DOSE_EXCEEDS_LIMIT:
            printf("    [Status] FAIL (Computed dose exceeds safety limit) | Dose unchanged = %.3f\n", dose);
            break;
    }
}

/* Orchestrator: Validates, computes intermediate result locally, checks post-condition,
 * and commits to caller-visible *out_dose ONLY on complete success. */
static ModError run_dosing_step(double flow_rate, double concentration, double max_limit,
                                double *out_dose, ModError *out_err) {
    if (out_dose == NULL || out_err == NULL) {
        return MOD_ERR_NULL_PTR;
    }

    /* Step 1: Validate inputs before touching caller outputs */
    ModError err = validate_dosing_inputs(flow_rate, concentration, max_limit);
    if (err != MOD_OK) {
        *out_err = err;
        return err; /* *out_dose remains strictly unchanged */
    }

    /* Step 2: Compute intermediate dose into a LOCAL variable */
    double temp_dose = 0.0;
    err = compute_dose_only(flow_rate, concentration, &temp_dose);
    if (err != MOD_OK) {
        *out_err = err;
        return err;
    }

    /* Step 3: Post-computation safety check (can fail AFTER intermediate result) */
    if (temp_dose > max_limit) {
        *out_err = MOD_ERR_DOSE_EXCEEDS_LIMIT;
        return MOD_ERR_DOSE_EXCEEDS_LIMIT; /* *out_dose remains strictly unchanged! */
    }

    /* Step 4: Commit outputs atomically only after all checks pass */
    *out_dose = temp_dose;
    *out_err = MOD_OK;
    return MOD_OK;
}

static void program5_modular_dosing(int run_demo_only) {
    printf("\n================ QUESTION 5: MODULAR DOSING (NO GLOBALS) ================\n");

    /* Caller initializes outputs */
    double caller_dose = 1.500;
    ModError caller_err = MOD_OK;

    printf("  Initial caller state: caller_dose = %.3f\n", caller_dose);

    /* Integration Test A: Independent validation & calculation */
    double standalone_dose = 0.0;
    if (validate_dosing_inputs(2.0, 1.25, 10.0) == MOD_OK) {
        compute_dose_only(2.0, 1.25, &standalone_dose);
        printf("  Test A (Independent calls): standalone_dose = %.3f\n", standalone_dose);
    }

    /* Integration Test B: Force failure AFTER intermediate dose (5.0 * 3.0 = 15.0 > limit 10.0) */
    printf("  Test B (Failure after intermediate calc: flow=5.0, conc=3.0, limit=10.0):\n");
    ModError rc = run_dosing_step(5.0, 3.0, 10.0, &caller_dose, &caller_err);
    report_mod_status(rc, caller_dose);

    /* Integration Test C: Re-invoke component after failure with valid inputs */
    printf("  Test C (Subsequent valid call: flow=2.5, conc=2.0, limit=10.0):\n");
    rc = run_dosing_step(2.5, 2.0, 10.0, &caller_dose, &caller_err);
    report_mod_status(rc, caller_dose);

    if (!run_demo_only) {
        double flow, conc, limit;
        printf("\nEnter custom (flow concentration max_limit), or 0 0 0 to skip: ");
        if (scanf("%lf %lf %lf", &flow, &conc, &limit) == 3 && !(flow == 0 && conc == 0 && limit == 0)) {
            rc = run_dosing_step(flow, conc, limit, &caller_dose, &caller_err);
            report_mod_status(rc, caller_dose);
        }
        clear_input_buffer();
    }
}

/* ============================================================================
 * MAIN MENU
 * ============================================================================ */
int main(void) {
    int choice = -1;

    while (1) {
        printf("\n====================================================================\n");
        printf("  CS101ES Personal Assignment (Roll No: 26261A0403)\n");
        printf("====================================================================\n");
        printf("  1. Question 1 - Quadratic Dosing Pump Calibration\n");
        printf("  2. Question 2 - Water Acidity & Turbidity Classification\n");
        printf("  3. Question 3 - Plant-by-Day Matrix Ranking\n");
        printf("  4. Question 4 - Safe Station Labels & Bounded Display\n");
        printf("  5. Question 5 - Modular Dosing Pipeline (Output Parameters)\n");
        printf("  6. Run All 5 Built-in Demonstrations\n");
        printf("  0. Exit\n");
        printf("Select an option: ");

        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input. Please enter a number 0-6.\n");
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1: program1_dosing_pump(0); break;
            case 2: program2_water_classification(0); break;
            case 3: program3_plant_ranking(0); break;
            case 4: program4_station_labels(0); break;
            case 5: program5_modular_dosing(0); break;
            case 6:
                program1_dosing_pump(1);
                program2_water_classification(1);
                program3_plant_ranking(1);
                program4_station_labels(1);
                program5_modular_dosing(1);
                break;
            case 0:
                printf("Exiting.\n");
                return 0;
            default:
                printf("Please choose an option between 0 and 6.\n");
                break;
        }
    }
    return 0;
}
