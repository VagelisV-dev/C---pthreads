#include <time.h>
#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>

const int N_cook = 2; // number of maximum cooks
const int N_oven = 15; // number of maximum ovens
const int N_packer = 2; // number of maximum packers
const int N_deliverer = 10; // number of maximum deliverers

const int T_orderlow = 1; // [T_order_low - T_order_high] : time range in which a new order arrives
const int T_orderhigh = 3;

const int N_orderlow = 1; // [N_order_low - N_order_high] : range of possible number of pizzas in each order
const int N_orderhigh = 5;

const double P_plain = 0.6; // possibility of plain pizza

const int T_paymentlow = 1; // [T_paymentlow - T_paymenthigh] : time range in which customer's card is charged
const int T_paymenthigh = 3;

const double P_fail = 0.1; // possibility of the charge to fail

const int C_plain = 10; // cost of a plain pizza
const int C_special = 12; // cost a special pizza

const int T_prep = 1; // preparation time for each pizza

const int T_bake = 10; // baking time for each pizza

const int T_pack = 1; // packing time for each pizza

const int T_dellow = 5; // [T_dellow - T_delhigh] : time range in which a deliverer delivers the order to the customer
const int T_delhigh = 15;

//Declaration of variables
int no_available_cooks;
int no_available_ovens;
int no_available_packers;
int no_available_deliverers;
double delivery_time;
double total_delivery_time;
double max_delivery_time;
double cold_time;
double total_cold_time;
double max_cold_time;
unsigned int seed;
int total_successful_orders = 0;
int total_failed_orders = 0;
int total_pizzas_sold_plain = 0;
int total_pizzas_sold_special = 0;
double total_income = 0.0;

//Declaration of mutexes
pthread_mutex_t mutex_no_available_cooks = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_no_available_ovens = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_no_available_packers = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_no_available_deliverers = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_total_successful_orders = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_total_pizzas_sold = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_total_income = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_total_delivery_time = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_max_delivery_time = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_total_cold_time = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_max_cold_time = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_lock_screen = PTHREAD_MUTEX_INITIALIZER;

//Declaration of conditions
pthread_cond_t cond_no_available_cooks = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_no_available_ovens = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_no_available_packers = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_no_available_deliverers = PTHREAD_COND_INITIALIZER;

//The message that is printed when each order is ready
void print_order_final(int oid, double deliver, double cold)
{
    printf("\nOrder with id %d was delivered in %f minutes and was getting cold for %f minutes.\n\n", oid, deliver, cold);
}
