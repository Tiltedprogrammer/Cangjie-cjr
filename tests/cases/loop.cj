package loop

func sum(n: Int64): Int64 {
    var total = 0
    var i = 0
    while (i < n) {
        total += i
        i += 1
    }
    return total
}

main(): Int64 {
    println(sum(10))
    return 0
}
