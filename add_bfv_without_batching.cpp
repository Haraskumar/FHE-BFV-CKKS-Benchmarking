//#include "seal/seal.h"
//#include <iostream>
//#include <vector>
//#include <chrono>
//
//using namespace std;
//using namespace seal;
//
//int main() {
//    // --- Setup ---
//    EncryptionParameters parms(scheme_type::bfv);
//    size_t poly_modulus_degree = 4096;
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
//
//    // --- Inputs ---
//    // Vectors of different sizes; we add up to the smaller size
//    vector<int64_t> vec1 = { 10, 20, 30, 40 };
//    vector<int64_t> vec2 = { 5, 15, 25 };
//    size_t min_size = min(vec1.size(), vec2.size());
//
//    vector<Ciphertext> encrypted_vec1(min_size);
//    vector<Ciphertext> encrypted_vec2(min_size);
//    vector<Ciphertext> encrypted_result(min_size);
//
//    // --- Process & Timing ---
//    auto start = chrono::high_resolution_clock::now();
//
//    for (size_t i = 0; i < min_size; i++) {
//        Plaintext p1(to_string(vec1[i])), p2(to_string(vec2[i]));
//        encryptor.encrypt(p1, encrypted_vec1[i]);
//        encryptor.encrypt(p2, encrypted_vec2[i]);
//
//        // Addition
//        evaluator.add(encrypted_vec1[i], encrypted_vec2[i], encrypted_result[i]);
//    }
//
//    auto end = chrono::high_resolution_clock::now();
//    chrono::duration<double, milli> elapsed = end - start;
//
//    // --- Output Results ---
//    cout << "Result: ";
//    for (size_t i = 0; i < min_size; i++) {
//        Plaintext p_res;
//        decryptor.decrypt(encrypted_result[i], p_res);
//        cout << p_res.to_string() << " ";
//    }
//
//    // --- Resource Usage ---
//    size_t space_bytes = encrypted_result.size() * encrypted_result[0].save_size();
//    cout << "\nTime: " << elapsed.count() << " ms" << endl;
//    cout << "Space (Ciphertext Vector): " << space_bytes / 1024.0 << " KB" << endl;
//
//    return 0;
//}