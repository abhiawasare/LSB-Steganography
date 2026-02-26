# 🔐 LSB Steganography in C

LSB (Least Significant Bit) Steganography is a C programming project used to hide secret text inside a BMP image without visibly changing the original image. 
It demonstrates file handling, bit manipulation, and basic data security concepts.

---

## 📌 Features
- Encode secret text into BMP image
- Decode hidden message from stego image
- Command line based execution
- Maintains original image quality
- Simple and efficient implementation

---

## 🛠️ Technologies Used
- C Programming
- File Handling
- Bit Manipulation
- BMP Image Processing

---

## ⚙️ Working Principle
This project uses the Least Significant Bit technique. The smallest bit of image pixel data is modified to embed secret information. 
Since only one bit changes, the difference is not noticeable to the human eye.

---

## ▶️ How to Compile & Run

### Compile  
gcc *.c

### 🔐 Encoding
./a.out -e beautiful.bmp secret.txt output.bmp

### 🔓 Decoding
./a.out -d output.bmp
