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
//    // CKKS requires a modulus chain for rescaling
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
//    RelinKeys relin_keys;
//    keygen.create_relin_keys(relin_keys);
//
//    Encryptor encryptor(context, public_key);
//    Evaluator evaluator(context);
//    Decryptor decryptor(context, secret_key);
//    CKKSEncoder encoder(context);
//
//    size_t slot_count = encoder.slot_count();
//
//    // --- Inputs ---
//    vector<double> vec1 = { 2.0, 3.0, 4.0, 5.0 };
//    vector<double> vec2 = { 0.5, 1.5 }; // Smaller vector
//    size_t original_max = max(vec1.size(), vec2.size());
//
//    // Padding with 0.0 to match slot count
//    vec1.resize(slot_count, 0.0);
//    vec2.resize(slot_count, 0.0);
//
//    // --- Process & Timing ---
//    auto start = chrono::high_resolution_clock::now();
//
//    Plaintext p1, p2;
//    Ciphertext c1, c2, c_res;
//
//    encoder.encode(vec1, scale, p1);
//    encoder.encode(vec2, scale, p2);
//    encryptor.encrypt(p1, c1);
//    encryptor.encrypt(p2, c2);
//
//    // 1. Homomorphic Multiplication
//    evaluator.multiply(c1, c2, c_res);
//
//    // 2. Relinearization
//    evaluator.relinearize_inplace(c_res, relin_keys);
//
//    // 3. Rescaling (Essential for CKKS to manage the scale bits)
//    evaluator.rescale_to_next_inplace(c_res);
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
//    for (size_t i = 0; i < original_max; i++) {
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