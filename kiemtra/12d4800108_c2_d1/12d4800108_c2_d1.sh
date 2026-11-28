#!/bin/bash
thu_muc_chay="$PWD"

# Khai bao bien
thu_muc=""
tien_to="file"
chay_thu=0
while getopts ":d:p:n" opt; do
    case "$opt" in
        d) thu_muc="$OPTARG" ;;
        p) tien_to="$OPTARG" ;;
        n) chay_thu=1 ;;
        *)
            echo "Loi: Tuy chon khong hop le" >&2
            exit 2
            ;;
    esac
done
# Kiem tra thu muc
if [[ -z "$thu_muc" ]]; then
    echo "Loi: Thieu tuy chon -d" >&2
    exit 2
fi

if ! cd "$thu_muc" 2>/dev/null; then
    echo "Loi: Khong vao duoc thu muc" >&2
    exit 2
fi

if [[ ! -w "." ]]; then
    echo "Loi: Khong co quyen ghi" >&2
    exit 2
fi
# Khai bao mang
declare -A thongke

stt=1
tong=0
# Duyet cac tep trong thu muc
for tep in *; do

    # Chi xu ly tep thong thuong
    [[ -f "$tep" ]] || continue

    ten="$tep"
    mo_rong=""

    # Tach phan mo rong
    if [[ "$ten" == *.* && "$ten" != .* ]]; then
        mo_rong="${ten##*.}"
        mo_rong="${mo_rong,,}"
        duoi=".$mo_rong"
    else
        duoi=""
        mo_rong="[khong co]"
    fi

    # Tao ten moi
    ten_moi=$(printf "%s_%03d%s" "$tien_to" "$stt" "$duoi")
    if [[ -e "$ten_moi" ]]; then
        echo "Loi: Tep $ten_moi da ton tai" >&2
        exit 2
    fi

    # Hien thi ket qua
    echo "$tep -> $ten_moi"

    # Neu khong co -n thi doi ten that
    if [[ $chay_thu -eq 0 ]]; then
        mv -- "$tep" "$ten_moi"
    fi

    # Dem so luong tep
    ((thongke["$mo_rong"]++))
    ((stt++))
    ((tong++))

done
# Thong ke ket qua
{
    echo
    printf "%-20s %10s\n" "Phan mo rong" "So luong"
    printf "%-20s %10s\n" "--------------------" "----------"

    for ext in "${!thongke[@]}"; do
        printf "%-20s %10d\n" "$ext" "${thongke[$ext]}"
    done

    printf "%-20s %10d\n" "Tong so tep" "$tong"

} | tee "$thu_muc_chay/doiten.log"


