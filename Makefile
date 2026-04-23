CXX = g++
CXXFLAGS = -O3 -fopenmp
TARGET = life_exec
INPUT = inputs/griglia_2048.txt
OUTPUT = outputs/risultato.txt

all: $(TARGET)

$(TARGET): main.cpp life.cpp
	$(CXX) $(CXXFLAGS) main.cpp life.cpp -o $(TARGET)

# TEST SCHEDULING
test_schedules: $(TARGET)
    @echo "TEST STATIC: "
    powershell -Command '$$env:OMP_SCHEDULE = "static"; ./life_exec inputs/griglia_2048.txt outputs/risultato.txt 2048 4'
    @echo "TEST GUIDED:"
    powershell -Command '$$env:OMP_SCHEDULE = "guided"; ./life_exec inputs/griglia_2048.txt outputs/risultato.txt 2048 4'
    @echo "TEST DYNAMIC: "
    powershell -Command '$$env:OMP_SCHEDULE = "dynamic"; ./life_exec inputs/griglia_2048.txt outputs/risultato.txt 2048 4'

# TEST PRIVATIZZAZIONE 
test_private:
	$(CXX) $(CXXFLAGS) -DUSE_PRIVATE main.cpp life.cpp -o $(TARGET)
	powershell -Command "$$env:OMP_SCHEDULE = 'guided'; ./$(TARGET) $(INPUT) $(OUTPUT) 2048 4"
test_firstprivate:
	$(CXX) $(CXXFLAGS) -DUSE_FIRSTPRIVATE main.cpp life.cpp -o $(TARGET)
	powershell -Command "$$env:OMP_SCHEDULE = 'guided'; ./$(TARGET) $(INPUT) $(OUTPUT) 2048 4"

# TEST PRIVATIZZAZIONE IMPLICITA VS ESPLICITA
test_privatizzazione_confronto:
	@echo TEST PRIVATIZZAZIONE IMPLICITA:
	$(CXX) $(CXXFLAGS) main.cpp life.cpp -o $(TARGET)
	powershell -Command "$$env:OMP_SCHEDULE = 'guided'; ./$(TARGET) $(INPUT) $(OUTPUT) 2048 4"
	@echo TEST PRIVATIZZAZIONE ESPLICITA:
	$(CXX) $(CXXFLAGS) -DUSE_PRIVATE main.cpp life.cpp -o $(TARGET)
	powershell -Command "$$env:OMP_SCHEDULE = 'guided'; ./$(TARGET) $(INPUT) $(OUTPUT) 2048 4"

# TEST STRONG SCALING 
test_scaling: $(TARGET)
	@echo "TEST STRONG SCALING (N=2048, schedule=guided)"
	@powershell -Command "\
		$$threads = @(1, 2, 4, 16, 64, 128, 192, 256,320, 384, 448, 512, 576, 640, 704, 768, 1024); \
		foreach ($$t in $$threads) { \
			$$env:OMP_SCHEDULE = 'guided'; \
			Write-Host \"Esecuzione $$t thread:\"; \
			./$(TARGET) $(INPUT) $(OUTPUT) 2048 $$t; \
		}"

# TEST GERARCHIA MEMORIA 
test_memoria: $(TARGET)
	@echo ANALISI GERARCHIA MEMORIA:
	@powershell -Command "\
		$$sizes = @(32, 64, 96, 128, 160, 224, 256, 456, 656, 708, 1024, 2048); \
		$$env:OMP_SCHEDULE = 'guided'; \
		foreach ($$N in $$sizes) { \
			echo \"[N=$$N]\"; \
			./$(TARGET) inputs/griglia_$$N.txt outputs/res_$$N.txt $$N 1; \
			./$(TARGET) inputs/griglia_$$N.txt outputs/res_$$N.txt $$N 4; \
		}"