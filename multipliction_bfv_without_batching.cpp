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
//    // Relinearization keys are required for multiplication
//    RelinKeys relin_keys;
//    keygen.create_relin_keys(relin_keys);
//
//    Encryptor encryptor(context, public_key);
//    Evaluator evaluator(context);
//    Decryptor decryptor(context, secret_key);
//
//    // --- Inputs ---
//    vector<int64_t> vec1 = { 2, 4, 6, 8 };
//    vector<int64_t> vec2 = { 3, 5, 7 }; // Smaller vector
//    size_t min_size = min(vec1.size(), vec2.size());
//
//    vector<Ciphertext> encrypted_result(min_size);
//
//    // --- Process & Timing ---
//    auto start = chrono::high_resolution_clock::now();
//
//    for (size_t i = 0; i < min_size; i++) {
//        Plaintext p1(to_string(vec1[i])), p2(to_string(vec2[i]));
//        Ciphertext c1, c2;
//
//        encryptor.encrypt(p1, c1);
//        encryptor.encrypt(p2, c2);
//
//        // Homomorphic Multiplication
//        evaluator.multiply(c1, c2, encrypted_result[i]);
//
//        // Relinearization: Reduces ciphertext size back to 2 from 3
//        evaluator.relinearize_inplace(encrypted_result[i], relin_keys);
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
//    cout << "Space (Resulting Ciphertexts): " << space_bytes / 1024.0 << " KB" << endl;
//
//    return 0;
//}