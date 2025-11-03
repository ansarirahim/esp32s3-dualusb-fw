#!/usr/bin/env python3
"""
Create password-protected ZIP archive of Multi-MCU infrastructure
Password: 078692
"""

import os
import sys
import zipfile
from pathlib import Path

def create_encrypted_zip(password="078692"):
    """Create password-protected ZIP with infrastructure files"""
    
    files_to_archive = [
        'scripts',
        'config',
        'boards',
        'Release_Artifacts_S3.zip',
        'DELIVERY_SUMMARY.txt',
        'RELEASE_STATUS_REPORT.md',
        'MULTI_MCU_BUILD_SUMMARY.md',
        'MICHAEL_RELEASE_READY.txt'
    ]
    
    output_file = 'Multi_MCU_Infrastructure_Encrypted.zip'
    
    print(f"Creating password-protected archive: {output_file}")
    print(f"Password: {password}")
    print(f"Files to archive: {len(files_to_archive)}")
    print()
    
    try:
        # Create ZIP with password
        with zipfile.ZipFile(output_file, 'w', zipfile.ZIP_DEFLATED) as zf:
            zf.setpassword(password.encode('utf-8'))
            
            for item in files_to_archive:
                item_path = Path(item)
                
                if item_path.is_file():
                    print(f"  Adding file: {item}")
                    zf.write(item, arcname=item)
                    
                elif item_path.is_dir():
                    print(f"  Adding directory: {item}/")
                    for root, dirs, files in os.walk(item):
                        for file in files:
                            file_path = Path(root) / file
                            arcname = str(file_path)
                            zf.write(file_path, arcname=arcname)
                            print(f"    - {arcname}")
        
        # Verify archive
        file_size = Path(output_file).stat().st_size
        size_mb = file_size / (1024 * 1024)
        
        print()
        print("=" * 60)
        print(f"✅ Archive created successfully!")
        print(f"   File: {output_file}")
        print(f"   Size: {size_mb:.2f} MB ({file_size:,} bytes)")
        print(f"   Password: {password}")
        print("=" * 60)
        
        return True
        
    except Exception as e:
        print(f"❌ Error creating archive: {e}")
        return False

if __name__ == "__main__":
    success = create_encrypted_zip()
    sys.exit(0 if success else 1)

