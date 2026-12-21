FROM gcc:13 AS builder
WORKDIR /build
COPY calculator.hpp main.cpp ./
RUN g++ -std=c++17 -O2 -static main.cpp -o calc
FROM scratch
COPY --from=builder /build/calc /calc
ENTRYPOINT ["/calc"]
