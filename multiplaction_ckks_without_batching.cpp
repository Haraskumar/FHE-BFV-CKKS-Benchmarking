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
//    // RelinKeys are required for multiplication
//    RelinKeys relin_keys;
//    keygen.create_relin_keys(relin_keys);
//
//    Encryptor encryptor(context, public_key);
//    Evaluator evaluator(context);
//    Decryptor decryptor(context, secret_key);
//    CKKSEncoder encoder(context);
//
//    // --- Inputs ---
//    vector<double> vec1 = { 2.5, 4.0, 10.0 };
//    vector<double> vec2 = { 2.0, 0.5 }; // Smaller vector
//    size_t min_size = min(vec1.size(), vec2.size());
//
//    vector<Ciphertext> encrypted_result(min_size);
//
//    // --- Process & Timing ---
//    auto start = chrono::high_resolution_clock::now();
//
//    for (size_t i = 0; i < min_size; i++) {
//        Plaintext p1, p2;
//        Ciphertext c1, c2;
//
//        encoder.encode(vec1[i], scale, p1);
//        encoder.encode(vec2[i], scale, p2);
//
//        encryptor.encrypt(p1, c1);
//        encryptor.encrypt(p2, c2);
//
//        // 1. Homomorphic Multiplication
//        evaluator.multiply(c1, c2, encrypted_result[i]);
//
//        // 2. Relinearization (Size 3 -> Size 2)
//        evaluator.relinearize_inplace(encrypted_result[i], relin_keys);
//
//        // 3. Rescaling (Reduces the scale back to ~2^40)
//        evaluator.rescale_to_next_inplace(encrypted_result[i]);
//    }
//
//    auto end = chrono::high_resolution_clock::now();
//    chrono::duration<double, milli> elapsed = end - start;
//
//    // --- Output Results ---
//    cout << "Result: " << fixed << setprecision(1);
//    for (size_t i = 0; i < min_size; i++) {
//        Plaintext p_res;
//        vector<double> decoded;
//        decryptor.decrypt(encrypted_result[i], p_res);
//        encoder.decode(p_res, decoded);
//        cout << decoded[0] << " ";
//    }
//
//    // --- Resource Usage ---
//    size_t space_bytes = encrypted_result.size() * encrypted_result[0].save_size();
//    cout << "\nTime: " << elapsed.count() << " ms" << endl;
//    cout << "Space (Resulting Ciphertexts): " << space_bytes / 1024.0 << " KB" << endl;
//
//    return 0;
//}