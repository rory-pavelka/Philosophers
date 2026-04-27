# Philosophers

This project is about recreating the *Dining Philosophers Problem*.

The project's main objective is the introduction of **threads** and **mutexes**.

Philosophers sit at a round table. Between each pair of philosophers, there is a fork. To eat spaghetti, a philosopher needs both the fork on their right and a fork on their left.

Every philosopher first eats for *time_to_eat* ms, then sleeps for *time_to_sleep* ms. Then they start thinking until they eat again.

If the philospher doesn't start eating at most *time_to_die* ms after they previously started eating or after the start of the simulation if they haven't eaten yet, they die and the simulation stops.

The simulation also stops after every philosopher eats *how_many_times_each_philosopher_must_eat*, if specified.

## Instructions

To compile the program, run
```
make
```

To execute the program, run
```
./philo *number_of_philosophers* *time_to_die* *time_to_eat* *time_to_sleep* *(how_many_times_each_philosopher_must_eat - optional argument)*
```

## Sample usage
```
./philo 2 130 60 60 5
```
- no one dies and the simulation stops after they all eat five times

```
./philo 15 400 150 150
```
- the philosophers split into two groups of seven but the 15th is left out and prevents someone from the first group from eating in time

```
./philo 4 300 200 200
```
- again, someone from the first group dies, but now because of someone from the second group, not the odd one

```
./philo 1 800 200 200
```
- one philosopher has just one fork, so they take it but can't start eating and eventually die
