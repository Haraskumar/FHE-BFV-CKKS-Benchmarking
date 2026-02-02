//#include "seal/seal.h"
//#include <iostream>
//#include <vector>
//#include <chrono>
//#include <numeric>
//
//using namespace std;
//using namespace seal;
//
//int main() {
//    // --- Setup ---
//    EncryptionParameters parms(scheme_type::bfv);
//    size_t poly_modulus_degree = 8192; // Higher degree allows more slots
//    parms.set_poly_modulus_degree(poly_modulus_degree);
//    parms.set_coeff_modulus(CoeffModulus::BFVDefault(poly_modulus_degree));
//    parms.set_plain_modulus(PlainModulus::Batching(poly_modulus_degree, 20));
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
//    BatchEncoder batch_encoder(context);
//
//    size_t slot_count = batch_encoder.slot_count();
//
//    // --- Inputs ---
//    vector<int64_t> vec1 = { 10, 20, 30, 40, 50 };
//    vector<int64_t> vec2 = { 5, 5, 5 }; // Smaller vector
//
//    // Padding vec2 with zeros to match slot_count (or at least vec1 size)
//    vec1.resize(slot_count, 0);
//    vec2.resize(slot_count, 0);
//
//    // --- Process & Timing ---
//    auto start = chrono::high_resolution_clock::now();
//
//    Plaintext p1, p2;
//    Ciphertext c1, c2, c_res;
//
//    // Batching & Encrypting
//    batch_encoder.encode(vec1, p1);
//    batch_encoder.encode(vec2, p2);
//    encryptor.encrypt(p1, c1);
//    encryptor.encrypt(p2, c2);
//
//    // Single SIMD Addition
//    evaluator.add(c1, c2, c_res);
//
//    auto end = chrono::high_resolution_clock::now();
//    chrono::duration<double, milli> elapsed = end - start;
//
//    // --- Output Results ---
//    Plaintext p_res;
//    vector<int64_t> result;
//    decryptor.decrypt(c_res, p_res);
//    batch_encoder.decode(p_res, result);
//
//    cout << "Result (first 5 elements): ";
//    for (size_t i = 0; i < 5; i++) cout << result[i] << " ";
//
//    // --- Resource Usage ---
//    size_t space_bytes = c_res.save_size();
//    cout << "\nTime: " << elapsed.count() << " ms" << endl;
//    cout << "Space (Single Batched Ciphertext): " << space_bytes / 1024.0 << " KB" << endl;
//
//    return 0;
//}