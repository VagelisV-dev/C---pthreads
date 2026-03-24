#include "functions.h"

void *Pizzeria(void *order_id){
    int *oid;
    oid = (int *)order_id;
    unsigned int seedp = seed^(*oid); // initialize a seed unique for each thread
    int rc;
    struct timespec order_start; // when the order is given
    struct timespec order_prep; // when the order starts being prepared
    struct timespec order_bake; // when the order is inserted in the oven
    struct timespec order_stop; // when the order is out of the oven
    struct timespec order_deliver; // when the order is delivered to the customer

    //get the time the order was given
    clock_gettime(CLOCK_REALTIME, &order_start);
    printf("Taking order %d.\n", *oid);
    //WAITING TIME: find a cook to take the order
    rc = pthread_mutex_lock(&mutex_no_available_cooks);
    if(rc != 0){
        printf("Mutex: Error in locking with code %d\n", rc);
        pthread_exit(&rc);
    }
    while(no_available_cooks<=0){
        rc = pthread_cond_wait(&cond_no_available_cooks, &mutex_no_available_cooks);
        if(rc != 0){
            printf("Mutex: Error in condition wait with code %d\n", rc);
            pthread_exit(&rc);
        }
    }
    printf("Cook was found for order %d.\n", *oid);
    --no_available_cooks; // available cook was found and taken for the order
    rc = pthread_mutex_unlock(&mutex_no_available_cooks);
    if(rc != 0){
        printf("Mutex: Error in unlocking with code %d\n", rc);
        pthread_exit(&rc);
    }
    //get the time the order was started to be prepared
    clock_gettime(CLOCK_REALTIME, &order_prep);
    //PREPARATION TIME: how many pizzas need to be prepared
    int no_pizzas = rand() % N_orderhigh + N_orderlow;
    //prepare each pizza for T_prep duration
    sleep(no_pizzas*T_prep);
    printf("%d pizzas prepared for order %d.\n", no_pizzas, *oid);
    //BAKE TIME: firstly wait for an oven to be empty for the pizzas
    rc = pthread_mutex_lock(&mutex_no_available_ovens);
    if(rc != 0){
        printf("Mutex: Error in locking with code %d\n", rc);
        pthread_exit(&rc);
    }
    while(no_available_ovens<=0){
        rc = pthread_cond_wait(&cond_no_available_ovens, &mutex_no_available_ovens);
        if(rc != 0){
            printf("Mutex: Error in condition wait with code %d\n", rc);
            pthread_exit(&rc);
        }
    }
    printf("Oven was found for order %d, starting to bake...\n", *oid);
    --no_available_ovens; // empty oven was found and pizzas were inserted for the baking
    rc = pthread_mutex_unlock(&mutex_no_available_ovens);
    if(rc != 0){
        printf("Mutex: Error in unlocking with code %d\n", rc);
        pthread_exit(&rc);
    }
    //The cook is released because the pizzas were inserted in the oven after their preparation
    rc = pthread_mutex_lock(&mutex_no_available_cooks);
    if(rc != 0){
        printf("Mutex: Error in locking with code %d\n", rc);
        pthread_exit(&rc);
    }
    ++no_available_cooks;
    pthread_cond_signal(&cond_no_available_cooks);
    rc = pthread_mutex_unlock(&mutex_no_available_cooks);
    if(rc != 0){
        printf("Mutex: Error in unlocking with code %d\n", rc);
        pthread_exit(&rc);
    }
    //get the time the pizzas were inserted in the oven
    clock_gettime(CLOCK_REALTIME, &order_bake);
    //BAKE TIME: baking is simulated with the use of sleep for a standard duration and they will wait in the oven
    // until a deliverer takes them
    sleep(T_bake);
    printf("Pizzas for order %d are done, waiting for packer!\n", *oid);
    //The pizzas are done but the oven is occupied, and will be released as soon as a packer is found to pack the pizzas
    rc = pthread_mutex_lock(&mutex_no_available_packers);
    if(rc != 0){
        printf("Mutex: Error in locking with code %d\n", rc);
        pthread_exit(&rc);
    }
    while(no_available_packers<=0){
        rc = pthread_cond_wait(&cond_no_available_packers, &mutex_no_available_packers);
        if(rc != 0){
            printf("Mutex: Error in condition wait with code %d\n", rc);
            pthread_exit(&rc);
        }
    }
    printf("Packer was found for order %d ...\n", *oid);
    --no_available_packers; // available packer was found to pack the order
    //get the time the pizzas were out of the oven
    rc = pthread_mutex_unlock(&mutex_no_available_packers);
    if(rc != 0){
        printf("Mutex: Error in unlocking with code %d\n", rc);
        pthread_exit(&rc);
    }
    clock_gettime(CLOCK_REALTIME, &order_stop);
    //Now the oven is ready to be released
    rc = pthread_mutex_lock(&mutex_no_available_ovens);
    if(rc != 0){
        printf("Mutex: Error in locking with code %d\n", rc);
        pthread_exit(&rc);
    }
    ++no_available_ovens;
    pthread_cond_signal(&cond_no_available_ovens);
    rc = pthread_mutex_unlock(&mutex_no_available_ovens);
    if(rc != 0){
        printf("Mutex: Error in unlocking with code %d\n", rc);
        pthread_exit(&rc);
    }
	//The pizzas are packed but the packer is occupied, and will be released as soon as a deliverer is found to take them out
    rc = pthread_mutex_lock(&mutex_no_available_deliverers);
    if(rc != 0){
        printf("Mutex: Error in locking with code %d\n", rc);
        pthread_exit(&rc);
    }
    while(no_available_deliverers<=0){
        rc = pthread_cond_wait(&cond_no_available_deliverers, &mutex_no_available_deliverers);
        if(rc != 0){
            printf("Mutex: Error in condition wait with code %d\n", rc);
            pthread_exit(&rc);
        }
    }
    printf("Deliverer was found for order %d, the deliverer is on route...\n", *oid);
    --no_available_deliverers; // available deliverer was found to deliver the order
    //get the time the pizzas were out of the oven
    rc = pthread_mutex_unlock(&mutex_no_available_deliverers);
    if(rc != 0){
        printf("Mutex: Error in unlocking with code %d\n", rc);
        pthread_exit(&rc);
    }
    clock_gettime(CLOCK_REALTIME, &order_stop);
    //Now the packer is ready to be released
    rc = pthread_mutex_lock(&mutex_no_available_packers);
    if(rc != 0){
        printf("Mutex: Error in locking with code %d\n", rc);
        pthread_exit(&rc);
    }
    ++no_available_packers;
    pthread_cond_signal(&cond_no_available_packers);
    rc = pthread_mutex_unlock(&mutex_no_available_packers);
    if(rc != 0){
        printf("Mutex: Error in unlocking with code %d\n", rc);
        pthread_exit(&rc);
    }
    //DELIVERY TIME: now the delivery of the pizza is simulated with the use of sleep for a random duration,
    // the first time for the deliverer to reach the customer and the second time for the return to the pizzeria
    int T_delivery = rand()%T_delhigh + T_dellow;
    sleep(T_delivery);
    printf("Order for %d finally delivered!\n", *oid);
    //get the time the order was delivered
    clock_gettime(CLOCK_REALTIME, &order_deliver);
    //wait once again for the return
    sleep(T_delivery);
    //deliverer is back to the pizzeria and will be now released
    rc = pthread_mutex_lock(&mutex_no_available_deliverers);
    if(rc != 0){
        printf("Mutex: Error in locking with code %d\n", rc);
        pthread_exit(&rc);
    }
    ++no_available_deliverers;
    pthread_cond_signal(&cond_no_available_deliverers);
    rc = pthread_mutex_unlock(&mutex_no_available_deliverers);
    if(rc != 0){
        printf("Mutex: Error in unlocking with code %d\n", rc);
        pthread_exit(&rc);
    }
    //update total cold time and total order time
    rc = pthread_mutex_lock(&mutex_total_cold_time);
    if(rc != 0) {
        printf("Mutex: Error in locking with code %d\n", rc);
        pthread_exit(&rc);
    }
    cold_time = order_deliver.tv_sec - order_stop.tv_sec;
    total_cold_time += cold_time;
    //update max cold time
    rc = pthread_mutex_lock(&mutex_max_cold_time);
    if(rc != 0) {
        printf("Mutex: Error in locking with code %d\n", rc);
        pthread_exit(&rc);
    }
    if(cold_time>max_cold_time){
        max_cold_time = cold_time;
    }
    rc = pthread_mutex_unlock(&mutex_max_cold_time);
    if(rc != 0){
        printf("Mutex: Error in unlocking with code %d\n", rc);
        pthread_exit(&rc);
    }
    rc = pthread_mutex_lock(&mutex_total_delivery_time);
    if(rc != 0) {
        printf("Mutex: Error in locking with code %d\n", rc);
        pthread_exit(&rc);
    }
    rc = pthread_mutex_lock(&mutex_lock_screen);
    if(rc != 0){
        printf("Mutex: Error in locking with code %d\n", rc);
        pthread_exit(&rc);
    }
    // update total_successful_orders
    rc = pthread_mutex_lock(&mutex_total_successful_orders);
    if (rc != 0) {
        printf("Mutex: Error in locking with code %d\n", rc);
        pthread_exit(&rc);
    }
    total_successful_orders++;
    rc = pthread_mutex_unlock(&mutex_total_successful_orders);
    if (rc != 0) {
        printf("Mutex: Error in unlocking with code %d\n", rc);
        pthread_exit(&rc);
    }

    // update total_pizzas_sold_plain and total_pizzas_sold_special
    rc = pthread_mutex_lock(&mutex_total_pizzas_sold);
    if (rc != 0) {
        printf("Mutex: Error in locking with code %d\n", rc);
        pthread_exit(&rc);
    }
    total_pizzas_sold_plain += no_pizzas; // assuming plain pizzas
    total_pizzas_sold_special += (no_pizzas - 1); // assuming one special pizza per order
    rc = pthread_mutex_unlock(&mutex_total_pizzas_sold);
    if (rc != 0) {
        printf("Mutex: Error in unlocking with code %d\n", rc);
        pthread_exit(&rc);
    }

    // update total_income
    rc = pthread_mutex_lock(&mutex_total_income);
    if (rc != 0) {
        printf("Mutex: Error in locking with code %d\n", rc);
        pthread_exit(&rc);
    }
    total_income += (no_pizzas * C_plain) + (C_special * (no_pizzas - 1));
    rc = pthread_mutex_unlock(&mutex_total_income);
    if (rc != 0) {
        printf("Mutex: Error in unlocking with code %d\n", rc);
        pthread_exit(&rc);
    }
    delivery_time = cold_time + ((order_stop.tv_sec - order_bake.tv_sec) + (order_bake.tv_sec - order_prep.tv_sec) + (order_prep.tv_sec - order_start.tv_sec));
    total_delivery_time += delivery_time;
    //print the final order message
    print_order_final(*oid, delivery_time, cold_time);
    rc = pthread_mutex_unlock(&mutex_lock_screen);
    if(rc != 0){
        printf("Mutex: Error in unlocking with code %d\n", rc);
        pthread_exit(&rc);
    }
    //update max waiting time
    rc = pthread_mutex_lock(&mutex_max_delivery_time);
    if(rc != 0) {
        printf("Mutex: Error in locking with code %d\n", rc);
        pthread_exit(&rc);
    }
    if(delivery_time>max_delivery_time){
        max_delivery_time = delivery_time;
    }
    rc = pthread_mutex_unlock(&mutex_max_delivery_time);
    if(rc != 0){
        printf("Mutex: Error in unlocking with code %d\n", rc);
        pthread_exit(&rc);
    }
    rc = pthread_mutex_unlock(&mutex_total_delivery_time);
    if(rc != 0){
        printf("Mutex: Error in unlocking with code %d\n", rc);
        pthread_exit(&rc);
    }
    rc = pthread_mutex_unlock(&mutex_total_cold_time);
    if(rc != 0){
        printf("Mutex: Error in unlocking with code %d\n", rc);
        pthread_exit(&rc);
    }
    pthread_exit(oid);
}

int main(int argc, char *argv[]) {

    if(argc != 3) {
        printf("Parameter number error.\n\n");
        exit(-1);
    }

    int N_cust = atoi(argv[1]);
    if(N_cust < 0) {
        printf("Customer number error: Negative number.\n\n");
        exit(-1);
    }

    seed = atoi(argv[2]);

    printf("\nWelcome to the OS Pizzeria!\nWe got %d customers and the seed is %d!\n\n", N_cust, seed);

    //initialize variables to be used
    delivery_time = 0;
    total_delivery_time = 0;
    max_delivery_time = 0;
    total_cold_time = 0;
    max_cold_time = 0;
    no_available_cooks = N_cook;
    no_available_ovens = N_oven;
    no_available_packers = N_packer;
    no_available_deliverers = N_deliverer;

    //initialize order id's
    int order_id[N_cust];
    for(int i = 0; i < N_cust; ++i) {
        order_id[i] = i + 1;
    }

    //initialize order threads
    pthread_t *threads;
    threads = malloc(N_cust * sizeof(pthread_t));
    if (threads == NULL) {
        printf("Error allocating memory.\n");
        exit(-1);
    }

    int rc;
    for (int i = 0; i < N_cust; ++i) {
        rc = pthread_create(&threads[i], NULL, &Pizzeria, &order_id[i]);
        //simulate the waiting time for the next order to come
        int wait = rand() % T_orderhigh + T_orderlow;
        sleep(wait);
        if (rc != 0) {
            printf("Error: pthread_create() returned %d\n", rc);
            exit(-1);
        }
    }

    //join threads
    void *status;
    for (int i = 0; i < N_cust; i++) {
        rc = pthread_join(threads[i], &status);
        if (rc != 0) {
            printf("Error: pthread_join() returned %d on thread %d\n", rc, order_id[i]);
            exit(-1);
        }
    }

    // Print additional statistics
    printf("\nTotal Successful Orders: %d\n", total_successful_orders);
    printf("Total Failed Orders: %d\n", total_failed_orders);
    printf("Total Pizzas Sold (Plain): %d\n", total_pizzas_sold_plain);
    printf("Total Pizzas Sold (Special): %d\n", total_pizzas_sold_special);
    printf("Total Income: %.2f\n", total_income);

    // Print average delivery time
    printf("Average delivery time is %.6f minutes\n", total_delivery_time / N_cust);

    // Print max delivery time
    printf("Max delivery time is %.6f minutes", max_delivery_time);

    // Print average order cold time
    printf("\nAverage cold time is %.6f minutes\n", total_cold_time / N_cust);

    // Print max order cold time
    printf("Max cold time is %.6f minutes\n\n", max_cold_time);

    free(threads);
    return 1;
}
