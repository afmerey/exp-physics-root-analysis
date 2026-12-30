{
    gStyle->SetOptFit(1111);
    TCanvas *c1 = new TCanvas("c1", "Franck-Hertz Peak Fits (U2=8.5V, U3=5.0V)", 1000, 700);
    c1->SetGrid();

    // 4 sütunlu dosyadan okuma
    TGraphErrors *gr = new TGraphErrors("u2_8.5_u3_5_4col.txt", "%lg %lg %lg %lg");
    gr->SetTitle("Franck-Hertz Spectrum (U_{2}=8.5 V, U_{3}=5.0 V);Accelerating Voltage U_{1} (V);Anode Current I_{A} (nA)");
    gr->SetMarkerStyle(20);
    gr->SetMarkerColor(kBlue);
    gr->SetMarkerSize(0.6);
    gr->SetLineColor(kGray);
    gr->Draw("AP");

    // 1. Tepe Gauss Fiti (U1 ~ 14.95 V)
    TF1 *gauss1 = new TF1("gauss1", "gaus", 13.8, 15.8);
    gauss1->SetParameters(1.39, 14.95, 1.0);
    gauss1->SetLineColor(kRed);
    gauss1->SetLineWidth(3);
    gauss1->SetParNames("Constant_{1}", "#mu_{1}", "#sigma_{1}");
    gr->Fit(gauss1, "R");

    // 2. Tepe Gauss Fiti (U1 ~ 31.39 V)
    TF1 *gauss2 = new TF1("gauss2", "gaus", 30.0, 32.5);
    gauss2->SetParameters(6.01, 31.39, 1.2);
    gauss2->SetLineColor(kGreen);
    gauss2->SetLineWidth(3);
    gauss2->SetParNames("Constant_{2}", "#mu_{2}", "#sigma_{2}");
    gr->Fit(gauss2, "R+");

    // 3. Tepe Gauss Fiti (U1 ~ 49.15 V)
    TF1 *gauss3 = new TF1("gauss3", "gaus", 47.5, 50.2);
    gauss3->SetParameters(8.44, 49.15, 1.5);
    gauss3->SetLineColor(kMagenta);
    gauss3->SetLineWidth(3);
    gauss3->SetParNames("Constant_{3}", "#mu_{3}", "#sigma_{3}");
    gr->Fit(gauss3, "R+");

    // 4. Tepe Gauss Fiti (U1 ~ 68.53 V)
    TF1 *gauss4 = new TF1("gauss4", "gaus", 66.8, 69.5);
    gauss4->SetParameters(11.31, 68.53, 1.8);
    gauss4->SetLineColor(kOrange);
    gauss4->SetLineWidth(3);
    gauss4->SetParNames("Constant_{4}", "#mu_{4}", "#sigma_{4}");
    gr->Fit(gauss4, "R+");

    c1->Update();

    // Fit parametrelerinin çekilmesi
    double mu1 = gauss1->GetParameter(1);
    double err1 = gauss1->GetParError(1);

    double mu2 = gauss2->GetParameter(1);
    double err2 = gauss2->GetParError(1);

    double mu3 = gauss3->GetParameter(1);
    double err3 = gauss3->GetParError(1);

    double mu4 = gauss4->GetParameter(1);
    double err4 = gauss4->GetParError(1);

    // Ardışık farklar ve hata yayılımı: Delta E = mu_{i+1} - mu_i
    double dE1 = mu2 - mu1;
    double dE1_err = std::sqrt(err2 * err2 + err1 * err1);

    double dE2 = mu3 - mu2;
    double dE2_err = std::sqrt(err3 * err3 + err2 * err2);

    double dE3 = mu4 - mu3;
    double dE3_err = std::sqrt(err4 * err4 + err3 * err3);

    // Ters varyans ağırlıkları (w = 1 / sigma^2)
    double w1 = 1.0 / (dE1_err * dE1_err);
    double w2 = 1.0 / (dE2_err * dE2_err);
    double w3 = 1.0 / (dE3_err * dE3_err);

    double sumWeights = w1 + w2 + w3;
    double wMean = (w1 * dE1 + w2 * dE2 + w3 * dE3) / sumWeights;
    double wMeanErr = 1.0 / std::sqrt(sumWeights);

    std::cout << "\n========================================================" << std::endl;
    std::cout << "        SET: U2 = 8.5 V, U3 = 5.0 V FIT SONUCLARI       " << std::endl;
    std::cout << "========================================================" << std::endl;
    std::cout << "Tepe 1: mu = " << mu1 << " +/- " << err1 << " V" << std::endl;
    std::cout << "Tepe 2: mu = " << mu2 << " +/- " << err2 << " V" << std::endl;
    std::cout << "Tepe 3: mu = " << mu3 << " +/- " << err3 << " V" << std::endl;
    std::cout << "Tepe 4: mu = " << mu4 << " +/- " << err4 << " V" << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;
    std::cout << "Delta E_1 = " << dE1 << " +/- " << dE1_err << " eV" << std::endl;
    std::cout << "Delta E_2 = " << dE2 << " +/- " << dE2_err << " eV" << std::endl;
    std::cout << "Delta E_3 = " << dE3 << " +/- " << dE3_err << " eV" << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;
    std::cout << "Grafik Agirlikli Ortalama <Delta E> = " << wMean << " +/- " << wMeanErr << " eV" << std::endl;
    std::cout << "========================================================\n" << std::endl;

}                                             