# artus worklog

## 2026-12-30 which way the elbow points

The old bend direction is carried along by the shortest turn from the old
limb direction to the new one. That keeps the knee where the animation had
it and is continuous when the weight grows from 0. Only a limb that is
straight now (bend offset under 5 % of the upper bone) takes the default:
knees forward, elbows down, back and a little outward.

## 2026-12-31 balance

Only feet within 2 % of body height of the lowest one carry weight. The
area under them is shrunk to 80 %, so nobody balances on a toe tip. The
hips move, the ankles are put back by the leg solver, and that moves the
weight again, so it runs up to six times; two or three are usual.
