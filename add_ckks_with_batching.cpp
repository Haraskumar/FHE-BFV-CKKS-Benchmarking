//#include "seal/seal.h"
//#include <iostream>
//#include <vector>
//#include <chrono>
//#include <iomanip>
//
//using namespace std;
//using namespace seal;
//
//int main() {
//    // --- Setup ---
//    EncryptionParameters parms(scheme_type::ckks);
//    size_t poly_modulus_degree = 8192;
//    parms.set_poly_modulus_degree(poly_modulus_degree);
//    parms.set_coeff_modulus(CoeffModulus::Create(poly_modulus_degree, { 60, 40, 40, 60 }));
//
//    double scale = pow(2.0, 40);
//
//    SEALContext context(parms);
//    KeyGenerator keygen(context);
//    SecretKey secret_key = keygen.secret_key();
//    PublicKey public_key;
//    keygen.create_public_key(public_key);
//
//    Encryptor encryptor(context, public_key);
//    Evaluator evaluator(context);
//    Decryptor decryptor(context, secret_key);
//    CKKSEncoder encoder(context);
//
//    size_t slot_count = encoder.slot_count();
//
//    // --- Inputs ---
//    vector<double> vec1 = { 1.5, 2.5, 3.5, 4.5, 5.5 };
//    vector<double> vec2 = { 0.5, 0.5, 0.5 }; // Different size
//
//    // Padding: resize both to fit the slot count, filling with 0.0
//    size_t original_size = max(vec1.size(), vec2.size());
//    vec1.resize(slot_count, 0.0);
//    vec2.resize(slot_count, 0.0);
//
//    // --- Process & Timing ---
//    auto start = chrono::high_resolution_clock::now();
//
//    Plaintext p1, p2;
//    Ciphertext c1, c2, c_res;
//
//    // Batch encoding and encrypting
//    encoder.encode(vec1, scale, p1);
//    encoder.encode(vec2, scale, p2);
//    encryptor.encrypt(p1, c1);
//    encryptor.encrypt(p2, c2);
//
//    // Single SIMD addition for all slots
//    evaluator.add(c1, c2, c_res);
//
//    auto end = chrono::high_resolution_clock::now();
//    chrono::duration<double, milli> elapsed = end - start;
//
//    // --- Output Results ---
//    Plaintext p_res;
//    vector<double> result;
//    decryptor.decrypt(c_res, p_res);
//    encoder.decode(p_res, result);
//
//    cout << "Result: " << fixed << setprecision(1);
//    for (size_t i = 0; i < original_size; i++) {
//        cout << result[i] << " ";
//    }
//
//    // --- Resource Usage ---
//    size_t space_bytes = c_res.save_size();
//    cout << "\nTime: " << elapsed.count() << " ms" << endl;
//    cout << "Space (Single Batched Ciphertext): " << space_bytes / 1024.0 << " KB" << endl;
//
//    return 0;
//}