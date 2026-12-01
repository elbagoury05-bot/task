FROM gcc:13

WORKDIR /app
COPY main.cpp .

RUN g++ -o app main.cpp

CMD ["./app"]
