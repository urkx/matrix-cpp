## unoptimized results

```
----MatMul test----
Time for 0 x 0 dim: 0.001167ms
Time for 1000 x 1000 dim: 2474.76125ms
Time for 2000 x 2000 dim: 20930.370166ms
Time for 3000 x 3000 dim: 72714.426833ms
Time for 4000 x 4000 dim: 544728.226125ms
```

## variable instead of accesing data in every iteration

```
----MatMul test----
Time for 0 x 0 dim: 0.001042ms
Time for 1000 x 1000 dim: 1846.697792ms
Time for 2000 x 2000 dim: 14939.648917ms
Time for 3000 x 3000 dim: 50670.386458ms
Time for 4000 x 4000 dim: 231215.484417ms
```

## implementing triple _for_ loop

```
----MatMul test----
Time for 0 x 0 dim: 0.000333ms
Time for 1000 x 1000 dim: 911.486625ms
Time for 2000 x 2000 dim: 7382.428584ms
Time for 3000 x 3000 dim: 30851.906666ms
Time for 4000 x 4000 dim: 208409.520041ms
```
