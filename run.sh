mkdir cpp/build -p && cd cpp/build
cmake .. && make -j && ./main.elf $1
mv sig.csv ../../py && mv int_sig.csv ../../py
mv sig16.csv ../../py && mv int_sig16.csv ../../py && mv stat.csv ../../py
cd ../../py
python3 main.py