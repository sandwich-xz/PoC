import "math"
rule DIS_a { condition: true }
rule b { condition: true }
rule t { condition: math.to_number(1 of (DIS_a, b)) == 1 }
