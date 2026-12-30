{
   gStyle->SetOptFit(1111);
   TCanvas *c1 = new TCanvas("c1", "Canvas", 1400, 900);
   c1->SetGrid();


   TGraphErrors *mygraph = new TGraphErrors("Xray_35kV.txt");
   mygraph->SetTitle("Angle (degrees) - Intensity (Impulse/sec) Graph");

   mygraph->Draw("A*");
   mygraph->Print();
   
   mygraph->GetXaxis()->SetTitle("Angle (degrees)");
   mygraph->GetYaxis()->SetTitle("Intensity (Impulse/sec)");


   mygraph->GetXaxis()->SetLimits(0,25);
   mygraph->SetMinimum(10);
   mygraph->SetMaximum(1000);

    TF1 *gauss_fit = new TF1("gauss_fit","[0]*TMath::Gaus(x,[1],[2])",12.9,13.85);
 
   gauss_fit->SetParameters(400,13.4,0.5);

   gauss_fit->SetLineColor(kGreen);
   gauss_fit->SetLineWidth(5);
  
   mygraph->Fit(gauss_fit,"R");
 
   TF1 *gauss_fit2 = new TF1("gauss_fit","[0]*TMath::Gaus(x,[1],[2])",14.6,15.6);
 
   gauss_fit2->SetParameters(800,15.0,0.5);

   gauss_fit2->SetLineColor(kBlue);
   gauss_fit2->SetLineWidth(5);
  
   mygraph->Fit(gauss_fit2,"R+");

    TF1 *gauss_fit3 = new TF1("gauss_fit","[0]*TMath::Gaus(x,[1],[2])",7.1,8.1);
 
   gauss_fit3->SetParameters(800,15.0,0.5);

   gauss_fit3->SetLineColor(kRed);
   gauss_fit3->SetLineWidth(5);
  
   mygraph->Fit(gauss_fit3,"R++");
   

    TF1 *gauss_fit4 = new TF1("gauss_fit","[0]*TMath::Gaus(x,[1],[2])",19.7,20.5);
 
   gauss_fit4->SetParameters(50,20.0,0.5);

   gauss_fit4->SetLineColor(kGreen);
   gauss_fit4->SetLineWidth(5);
  
   mygraph->Fit(gauss_fit4,"R++");
   

   
    TF1 *gauss_fit5 = new TF1("gauss_fit","[0]*TMath::Gaus(x,[1],[2])",22.1,23.2);
 
   gauss_fit5->SetParameters(200,22.7,0.4);

   gauss_fit5->SetLineColor(kBlue);
   gauss_fit5->SetLineWidth(5);
  
   mygraph->Fit(gauss_fit5,"R++");
   

   c1->Update();


}
