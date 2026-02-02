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
//    // Scale determines precision in CKKS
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
//    // --- Inputs ---
//    vector<double> vec1 = { 1.5, 2.5, 3.5, 4.5 };
//    vector<double> vec2 = { 0.5, 0.5, 0.5 }; // Smaller vector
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
//        Plaintext p1, p2;
//        // Encoding individual values
//        encoder.encode(vec1[i], scale, p1);
//        encoder.encode(vec2[i], scale, p2);
//
//        encryptor.encrypt(p1, encrypted_vec1[i]);
//        encryptor.encrypt(p2, encrypted_vec2[i]);
//
//        // Homomorphic Addition
//        evaluator.add(encrypted_vec1[i], encrypted_vec2[i], encrypted_result[i]);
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
//        cout << decoded[0] << " "; // decoded[0] holds our single value
//    }
//
//    // --- Resource Usage ---
//    // Space is calculated by summing the size of all result ciphertexts
//    size_t space_bytes = encrypted_result.size() * encrypted_result[0].save_size();
//    cout << "\nTime: " << elapsed.count() << " ms" << endl;
//    cout << "Space (Ciphertext Vector): " << space_bytes / 1024.0 << " KB" << endl;
//
//    return 0;
//}