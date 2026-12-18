# Menedżer sesji w chmurze

Konfiguruje połączenie z usługą **Range Cloud**.

Ustawienia serwera:

- **Host**, **Port publiczny**, **Port prywatny** - adres serwera. Port publiczny służy do rejestracji, prywatny do pracy z plikami i innymi usługami.
- **Limit czasu** - jak długo czekać na odpowiedź, w milisekundach.
- **Certyfikat** - plik, za pomocą którego weryfikowana jest tożsamość serwera.
- **Weryfikacja** - jak ściśle weryfikowany jest serwer. Pozostaw **Pełna weryfikacja**; przy pozostałych opcjach tożsamość serwera nie jest w pełni gwarantowana.

Ustawienia klienta to Twój klucz prywatny, jego hasło i Twój certyfikat. Potwierdzają Twoją tożsamość, dlatego **nikomu nie udostępniaj klucza prywatnego ani jego hasła**.

Aby uzyskać certyfikat:

1. Kliknij **Zażądaj nowego certyfikatu** i wypełnij dane. **Nazwa pospolita** to Twoja nazwa użytkownika.
2. Kliknij **Generuj żądanie podpisania certyfikatu**.
3. Jeśli nie masz jeszcze konta, kliknij **Zarejestruj nowego użytkownika**. Jeśli masz już ważny certyfikat, użyj **Żądanie bezpośrednie**.
4. Potwierdź, że mają zostać użyte nowy klucz i certyfikat.

Przyciski wysyłania żądania testowego sprawdzają, czy serwer jest osiągalny. Zmiany potwierdź przyciskiem **OK**.
