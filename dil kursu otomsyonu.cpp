#include <iomanip> 
#include <cstring> 
#include <stdlib.h>
#include <conio.h>
#include <stdio.h> 
#include <fstream>                  
#include <iostream>
#include <string>

using namespace std;

struct Ogrenci
{
	char ad[20];
	char soyad[20];
	char ogrenilen_dil[20];
	char seviye[5];
	char ogr_no[10];
};

void OgrenciEkle();
void OgrenciSil();
void OgrenciDuzenle();
void OgrenciListele();
void OgrenciAra();
int main()
{
	char secim;
	char anamenu;
	do
	{
		cout << "HOSGELDINIZ" << endl;
		cout<<endl;
		cout << "Lutfen secim yapiniz" << endl;
		cout << "1-Ogrenci ekle" << endl;
		cout << "2-Ogrenci sil" << endl;
		cout << "3-Ogrenci duzenle" << endl;
		cout << "4-Ogrenci ara" << endl;
		cout << "5-Ogrenci listele" << endl;

		char secim;
		cin >> secim;

		switch (secim)
		{
		case '1':
		{
			OgrenciEkle();
			break;
		}
		case'2':
		{
			OgrenciSil();
			break;
		}
		case'3':
		{
			OgrenciDuzenle();
			break;
		}
		case'4':
		{
			OgrenciAra();
			break;
		}
		case'5':
		{
			OgrenciListele();
			break;
		}
		}
		cout << "Ana menuye donmek icin 'a' cikmak icin 'c' " << endl;
		anamenu = getche();
	} 
	while (anamenu == 'a');

	return 0;
}
Ogrenci ogr;
void OgrenciEkle()
{
	ofstream yaz("ogrenci.dat", ios::binary | ios::app);
	char secim;
	int adet = 0;

	do
	{
		cout << "Ogrenci adini giriniz:";
		cin >> ogr.ad;
		cout << "Ogrenci soyadini giriniz:";
		cin >> ogr.soyad;
		cout << "Ogrenci numarasini giriniz:";
		cin >> ogr.ogr_no;
		cout << "Ogrencinin ogrendigi dili giriniz:";
		cin >> ogr.ogrenilen_dil;
		cout << "ogrencinin seviyesini giriniz:";
		cin >> ogr.seviye;
		yaz.write((char*)&ogr, sizeof(ogr));
		adet++;
		cout << "Baska ogrenci eklemek ister misiniz?  ";
		secim = getche();
		cout << endl;
	} 
	while (secim == 'e' || secim == 'E');
	{
		cout << adet << " adet ogrenci eklendi." << endl;
		yaz.close();

	}
}

void OgrenciSil()
{
	char ogr_no[10];
	char secim = ' ';
	bool var = false;
	ifstream oku("ogrenci.dat", ios::binary | ios::app);

	oku.seekg(0, ios::end);
	int kayitsayisi = oku.tellg() / sizeof(ogr);
	cout << "Kaydini silmek istediginiz ogrencinin numarasini giriniz:";
	cin >> ogr_no;

	for (int i = 0; i < kayitsayisi; i++)
	{
		oku.seekg(i * sizeof(ogr));
		oku.read((char*)&ogr, sizeof(ogr));

		if (strcmp(ogr.ogr_no, ogr_no) == 0)
		{
			
                 cout<<endl;
				 cout << "Ogrencinin; " << endl;
				 cout << "Ad Soyad: " << ogr.ad << " " << ogr.soyad << endl;
				 cout << "Numara" << ogr.ogr_no << endl;
				 cout << "Ogrenilen dil ve seviyesi:" << ogr.ogrenilen_dil << "/" << endl;

				 cout << "silmek istediginiz ogrenci bu mu? (e,h)" << endl;
				 secim = getche();
				 
				 if (secim == 'e' || secim=='E')
				 {
					 var = true;
				 }
                 
				 if (secim == 'h' || secim == 'H')
				 {
					 Ogrenci y_ogr;
					 ofstream y_dosya("Yedek.dat", ios::app | ios::binary);

					 strcpy(y_ogr.ad, ogr.ad);
					 strcpy(y_ogr.soyad, ogr.soyad);
					 strcpy(y_ogr.ogr_no, ogr.ogr_no);
					 strcpy(y_ogr.ogrenilen_dil, ogr.ogrenilen_dil);
					 strcpy(y_ogr.seviye, ogr.seviye);


					 y_dosya.write((char*)&ogr, sizeof(ogr));
					 y_dosya.close();
				 }
		}
		else
		{
			Ogrenci y_ogr;
			ofstream y_dosya("Yedek.dat", ios::app | ios::binary);

			strcpy(y_ogr.ad, ogr.ad);
			strcpy(y_ogr.soyad, ogr.soyad);
			strcpy(y_ogr.ogr_no, ogr.ogr_no);
			strcpy(y_ogr.ogrenilen_dil, ogr.ogrenilen_dil);
			strcpy(y_ogr.seviye, ogr.seviye);
			
			y_dosya.write((char*)&ogr, sizeof(ogr));
			y_dosya.close();
		}
	}
	oku.close();
	if (var)
	{
		remove("ogrenci.dat");
		rename("Yedek.dat", "ogrenci.dat");
		cout << "\n Ogrenci silindi" << endl;
	}
	else
	{
		remove("Yedek.dat");
		cout << "\n Ogrenci bulunamadi" << endl;
	}
}

void OgrenciDuzenle()
{
	char ogrno[10];
	char secim = ' ';
	bool var = false;

	ifstream oku("ogrenci.dat", ios::binary | ios::app);

	oku.seekg(0, ios::end);

	int kayitsayisi = oku.tellg() / sizeof(ogr);

	cout << "Düzenleyeceginiz ogrencinin numarasini giriniz:";
	cin >> ogrno;

	for (int i = 0; i < kayitsayisi; i++)
	{
		oku.seekg(i * sizeof(ogr));
		oku.read((char*)&ogr, sizeof(ogr));

		if (strcmp(ogr.ogr_no, ogrno) == 0)
		{
			cout << endl;
			cout << "Ogrencinin; " << endl;
			cout << "Ad Soyad: " << ogr.ad << " " << ogr.soyad << endl;
			cout << "Numara" << ogr.ogr_no << endl;
			cout << "Ogrenilen dil ve seviyesi:" << ogr.ogrenilen_dil << "/" << ogr.seviye<< endl;
			
            cout <<"Duzeltmek istediginiz ogrenci bu mu? ";
			secim = getche();
			if (secim == 'E' || secim == 'e')
			{
				var = true;
				ofstream dosya("Yedek.dat", ios::app | ios::binary);
				cout << "\nOgrenci ad giriniz: ";
				cin >> ogr.ad;
				cout << "Ogrenci soyad giriniz: ";
				cin >> ogr.soyad;
				cout << "Ogrenci numarasi giriniz: ";
				cin >> ogr.ogr_no;
				cout << "Ogrencinin ogrendigi dili giriniz:";
				cin >> ogr.ogrenilen_dil;
				cout << "Ogrencinin seviyesini giriniz: ";
				cin >> ogr.seviye;
				dosya.write((char*)&ogr, sizeof(ogr));
				dosya.close();
			}
			else
			{
				Ogrenci y_ogr;
				ofstream y_dosya;
				y_dosya.open("Yedek.dat", ios::app | ios::binary);

				strcpy(y_ogr.ad, ogr.ad);
				strcpy(y_ogr.soyad, ogr.soyad);
				strcpy(y_ogr.ogr_no, ogr.ogr_no);
				strcpy(y_ogr.ogrenilen_dil, ogr.ogrenilen_dil);
				strcpy(y_ogr.seviye, ogr.seviye);

				y_dosya.write((char*)&y_ogr, sizeof(y_ogr));
				y_dosya.close();
			}
		}
	}
	oku.close();
	if (var)
	{
		remove("ogrenci.dat");
		rename("Yedek.dat", "ogrenci.dat");

		cout << "\nKayit duzeltildi." << endl;
	}
	else
	{
		remove("Yedek.dat");
		cout << "\nKayit bulunamadi." << endl;
	}

}

void OgrenciAra()
{

	ifstream oku("ogrenci.dat", ios::binary | ios::app);

	oku.seekg(0, ios::end);
	int kayit = oku.tellg() / sizeof(ogr);
	

	cout << "Aranan ogrencinin numarasini giriniz: ";
	char ogr_no[10];
	cin >> ogr_no;

	if (kayit > 0)
	{
		for (int i = 0; i < kayit; i++)
		{

			oku.seekg(i * sizeof(ogr));
			oku.read((char*)&ogr, sizeof(ogr));

			if (strcmp(ogr.ogr_no, ogr_no) == 0)
			{
				cout << "*Bulunan Ogrencinin Bilgileri*" << endl;
				cout << "Ad Soyad: " << ogr.ad << " " << ogr.soyad << endl;
				cout << "Numara" << ogr.ogr_no << endl;
				cout << "Ogrenilen dil ve seviyesi:" << ogr.ogrenilen_dil << "/" << ogr.seviye << endl;
			}
		}


	}
	else
		cout << "Ogrenci bulunamadi" << endl;

	oku.close();
}

void OgrenciListele()
{

	ifstream oku("ogrenci.dat", ios::binary | ios::app);

	oku.seekg(0, ios::end);
	int kayit = oku.tellg() / sizeof(ogr);
	cout << "Toplam kayitli ogrenci sayisi:" << kayit << endl;

	if (kayit > 0)
	{
		for (int i = 0; i < kayit; i++)
		{
			oku.seekg(i * sizeof(ogr));
			oku.read((char*)&ogr, sizeof(ogr));

			cout <<"*"<< i + 1 << ". Ogrencinin Bilgileri*" << endl;
			cout << "Ad Soyad: " << ogr.ad << " " << ogr.soyad << endl;
			cout << "Numara: " << ogr.ogr_no << endl;
			cout << "Ogrenilen dil ve seviyesi:" << ogr.ogrenilen_dil << "/" << ogr.seviye << endl;

		}


	}
	else
		cout << "Kayit bulunamadi." << endl;

	oku.close();
}
