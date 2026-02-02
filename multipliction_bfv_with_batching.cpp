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
//    size_t poly_modulus_degree = 8192;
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
//    // RelinKeys are mandatory for multiplication
//    RelinKeys relin_keys;
//    keygen.create_relin_keys(relin_keys);
//
//    Encryptor encryptor(context, public_key);
//    Evaluator evaluator(context);
//    Decryptor decryptor(context, secret_key);
//    BatchEncoder batch_encoder(context);
//
//    size_t slot_count = batch_encoder.slot_count();
//
//    // --- Inputs ---
//    vector<int64_t> vec1 = { 2, 4, 6, 8, 10 };
//    vector<int64_t> vec2 = { 3, 5, 2 }; // Smaller vector
//    size_t display_size = max(vec1.size(), vec2.size());
//
//    // Padding with zeros for multiplication
//    vec1.resize(slot_count, 0);
//    vec2.resize(slot_count, 0);
//
//    // --- Process & Timing ---
//    auto start = chrono::high_resolution_clock::now();
//
//    Plaintext p1, p2;
//    Ciphertext c1, c2, c_res;
//
//    batch_encoder.encode(vec1, p1);
//    batch_encoder.encode(vec2, p2);
//    encryptor.encrypt(p1, c1);
//    encryptor.encrypt(p2, c2);
//
//    // Multiplication
//    evaluator.multiply(c1, c2, c_res);
//
//    // Relinearization is essential after multiplication to keep ciphertext size at 2
//    evaluator.relinearize_inplace(c_res, relin_keys);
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
//    cout << "Result: ";
//    for (size_t i = 0; i < display_size; i++) cout << result[i] << " ";
//
//    // --- Resource Usage ---
//    size_t space_bytes = c_res.save_size();
//    cout << "\nTime: " << elapsed.count() << " ms" << endl;
//    cout << "Space (Single Batched Ciphertext): " << space_bytes / 1024.0 << " KB" << endl;
//
//    return 0;
//}